//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void send_response(int new_socket, const char *content) {
    char response[BUFFER_SIZE];

    // Simple HTTP response
    sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n%s", content);
    send(new_socket, response, strlen(response), 0);
}

void serve_html(int new_socket) {
    const char *html_template =
        "<!DOCTYPE html>"
        "<html lang='en'>"
        "<head>"
        "<meta charset='UTF-8'>"
        "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
        "<title>Hello World Plugin</title>"
        "<style>body { font-family: Arial, sans-serif; background-color: #f0f0f0; }</style>"
        "</head>"
        "<body>"
        "<h1>Hello World!</h1>"
        "<button onclick='getJoke()'>Get a Random Joke</button>"
        "<p id='joke'></p>"
        "<script>"
        "function getJoke() {"
        "  fetch('/joke')"
        "  .then(response => response.text())"
        "  .then(data => document.getElementById('joke').innerText = data);"
        "}"
        "</script>"
        "</body>"
        "</html>";

    send_response(new_socket, html_template);
}

void serve_jokes(int new_socket) {
    const char *jokes[] = {
        "Why did the scarecrow win an award? Because he was outstanding in his field!",
        "I told my wife she was drawing her eyebrows too high. She looked surprised!",
        "Why don't skeletons fight each other? They don't have the guts!",
        "What do you call fake spaghetti? An impasta!",
        "I would tell a joke about an elevator, but it's an uplifting experience!"
    };

    int joke_index = rand() % (sizeof(jokes) / sizeof(jokes[0]));
    send_response(new_socket, jokes[joke_index]);
}

void handle_request(int new_socket) {
    char buffer[BUFFER_SIZE];
    read(new_socket, buffer, sizeof(buffer) - 1);
    printf("Received request:\n%s\n", buffer);

    if (strstr(buffer, "GET /joke") != NULL) {
        serve_jokes(new_socket);
    } else if (strstr(buffer, "GET /") != NULL) {
        serve_html(new_socket);
    } else {
        const char *not_found = "HTTP/1.1 404 NOT FOUND\r\n\r\n";
        send(new_socket, not_found, strlen(not_found), 0);
    }

    close(new_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // Accept connections from any IP
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for client connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        if (new_socket >= 0) {
            handle_request(new_socket);
        } else {
            perror("Accept failed");
        }
    }

    return 0;
}