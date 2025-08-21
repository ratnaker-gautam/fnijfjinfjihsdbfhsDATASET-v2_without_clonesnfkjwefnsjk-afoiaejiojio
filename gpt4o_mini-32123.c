//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define RESPONSE_TEMPLATE "HTTP/1.1 200 OK\nContent-Length: %ld\nContent-Type: text/html\n\n%s"
#define HTML_PAGE "<html><body><h1>Welcome to Shannon's Simple Web Server!</h1><p>This is a basic HTTP response.</p></body></html>"

void handle_request(int client_socket) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_received;

    bytes_received = read(client_socket, buffer, BUFFER_SIZE - 1);
    if (bytes_received < 0) {
        perror("ERROR reading from socket");
        close(client_socket);
        return;
    }

    buffer[bytes_received] = '\0'; // Null-terminate the string

    if (strstr(buffer, "GET / HTTP/1.1") != NULL) {
        // Handle HTTP GET request
        const char *response_body = HTML_PAGE;
        long response_length = strlen(response_body);
        char response[BUFFER_SIZE];

        snprintf(response, sizeof(response), RESPONSE_TEMPLATE, response_length, response_body);

        write(client_socket, response, strlen(response));
    } else {
        // 404 Not Found response for other requests
        const char *not_found_response = "HTTP/1.1 404 Not Found\nContent-Length: 0\n\n";
        write(client_socket, not_found_response, strlen(not_found_response));
    }

    close(client_socket);
}

int create_socket() {
    int server_socket;
    struct sockaddr_in server_addr;

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    // Configure settings of the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET; // IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY; // Any incoming interface
    server_addr.sin_port = htons(PORT); // Port number

    // Bind the socket to the address and port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR on binding");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("ERROR on listen");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    return server_socket;
}

void run_server() {
    int server_socket = create_socket();
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_socket;

    printf("Simple Web Server running on port %d...\n", PORT);

    while (1) {
        // Accept incoming connections
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            perror("ERROR on accept");
            continue;
        }

        handle_request(client_socket);
    }

    close(server_socket);
}

int main(int argc, char *argv[]) {
    run_server();
    return 0;
}