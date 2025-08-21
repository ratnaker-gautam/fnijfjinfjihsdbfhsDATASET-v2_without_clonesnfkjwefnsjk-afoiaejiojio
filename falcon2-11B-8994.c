//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    // Create socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("Error creating socket");
        return 1;
    }

    // Bind socket to port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error binding socket");
        return 1;
    }

    // Listen for incoming connections
    listen(socket_fd, 5);
    printf("Listening on port %d...\n", PORT);

    // Accept incoming connection
    int client_socket_fd = accept(socket_fd, NULL, NULL);
    if (client_socket_fd == -1) {
        perror("Error accepting connection");
        return 1;
    }

    // Read command from client
    char buffer[256];
    if (read(client_socket_fd, buffer, sizeof(buffer)) < 0) {
        perror("Error reading from socket");
        return 1;
    }
    printf("Received command: %s\n", buffer);

    // Execute command
    switch (buffer[0]) {
        case 'L':
            printf("Turning on light...\n");
            // Code to turn on light
            break;
        case 'O':
            printf("Turning off light...\n");
            // Code to turn off light
            break;
        default:
            printf("Invalid command\n");
            break;
    }

    // Close socket
    close(client_socket_fd);
    close(socket_fd);
    return 0;
}