//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_connection(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_received = read(client_socket, buffer, sizeof(buffer) - 1);
    buffer[bytes_received] = '\0';

    printf("Received Request:\n%s\n", buffer);

    const char *response_template =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n"
        "\r\n"
        "<html>"
        "<head><title>Brave Plugin</title></head>"
        "<body>"
        "<h1>Welcome to the Brave Browser Plugin Simulation!</h1>"
        "<p>This is a simple HTTP server responding to your browser.</p>"
        "</body>"
        "</html>";

    write(client_socket, response_template, strlen(response_template));
    
    close(client_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket Failed");
        exit(EXIT_FAILURE);
    }

    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setsockopt Failed");
        exit(EXIT_FAILURE);
    }

    // Defining the server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind Failed");
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen Failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    // Accepting new connections
    while (1) {
        new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen);
        if (new_socket < 0) {
            perror("Accept Failed");
            continue; // Handle error but keep running.
        }
        
        // Handle the request in a new function
        handle_connection(new_socket);
    }

    return 0; // This point is never reached
}