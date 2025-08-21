//Falcon2-11B DATASET v1.0 Category: Browser Plugin ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

// Function to handle incoming connections
void handle_connection(int socket) {
    char buffer[1024];
    int bytes_received = recv(socket, buffer, sizeof(buffer), 0);
    if (bytes_received > 0) {
        printf("Received: %s\n", buffer);
    } else if (bytes_received == 0) {
        printf("Connection closed\n");
    } else {
        printf("Error receiving data\n");
    }
    close(socket);
}

int main() {
    int socket_fd, portno;
    struct sockaddr_in server_addr;

    // Create a socket
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(socket_fd, 5);
    printf("Listening on port %d...\n", PORT);

    while (1) {
        // Accept a connection
        int client_fd = accept(socket_fd, NULL, NULL);
        if (client_fd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        printf("Connected by %s:%d\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

        // Handle the connection
        handle_connection(client_fd);
    }

    close(socket_fd);
    return 0;
}