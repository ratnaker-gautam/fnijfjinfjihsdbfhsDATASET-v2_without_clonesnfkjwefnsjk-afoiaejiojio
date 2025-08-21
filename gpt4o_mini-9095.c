//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <errno.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void *handle_client(void *client_socket);
void send_html_response(int new_socket);
void send_javascript_script(int new_socket);
void error(const char *msg);

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("Socket creation failed");
    }

    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        error("Set socket options failed");
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error("Bind failed");
    }

    // Listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        error("Listen failed");
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            error("Accept failed");
        }

        // Create a thread for handling the client connections
        pthread_t client_thread;
        if (pthread_create(&client_thread, NULL, handle_client, (void *)&new_socket) != 0) {
            error("Thread creation failed");
        }
        pthread_detach(client_thread); // Detach the thread
    }

    close(server_fd);
    return 0;
}

void *handle_client(void *client_socket) {
    int sock = *(int *)client_socket;
    char buffer[BUFFER_SIZE] = {0};
    read(sock, buffer, BUFFER_SIZE);
    printf("%s\n", buffer); // Print the request to console

    // Send the HTML response
    send_html_response(sock);
    close(sock);
    return NULL;
}

void send_html_response(int new_socket) {
    const char *html_response = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "\r\n"
        "<html><head>"
        "<script type=\"text/javascript\">"
        "window.onload = function() { "
        "var paragraphs = document.getElementsByTagName('p'); "
        "for (var i = 0; i < paragraphs.length; i++) { "
        "paragraphs[i].style.backgroundColor = 'yellow'; "
        "paragraphs[i].style.color = 'blue'; "
        "}};"
        "</script>"
        "</head><body>"
        "<h1>Hello from your C Browser Plugin!</h1>"
        "<p>This is a sample paragraph.</p>"
        "<p>This paragraph will change background and font color!</p>"
        "</body></html>";

    write(new_socket, html_response, strlen(html_response));
}

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}