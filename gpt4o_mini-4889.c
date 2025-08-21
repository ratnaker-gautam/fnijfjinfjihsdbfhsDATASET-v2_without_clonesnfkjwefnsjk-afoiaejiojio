//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];
    const char *http_response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<!DOCTYPE html><html><body><h1>Welcome to My Simple Web Server!</h1></body></html>";

    // Step 1: Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Step 2: Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Step 3: Define the server address
    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Any incoming interface
    address.sin_port = htons(PORT); // Convert to big-endian

    // Step 4: Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Step 5: Prepare to listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("🔌🔌 Server is listening on port %d...\n", PORT);

    // Step 6: Main loop to accept and handle incoming connections
    while (1) {
        printf("🎉 Waiting for a new connection...\n");
        
        // Accept a connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Shocked!! Someone is here! Let's communicate!
        printf("😲 Connection established with %s:%d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        // Read the incoming request
        int valread = read(new_socket, buffer, BUFFER_SIZE);
        if (valread < 0) {
            perror("Read failed");
            close(new_socket);
            continue;
        }

        printf("📜 Received request:\n%s\n", buffer);

        // Send the HTTP response
        send(new_socket, http_response, strlen(http_response), 0);
        printf("📤 Sent response to client.\n");

        // Close the socket
        close(new_socket);
        printf("👋 Connection closed.\n");
    }

    // Cleanup
    close(server_fd);
    return 0;
}