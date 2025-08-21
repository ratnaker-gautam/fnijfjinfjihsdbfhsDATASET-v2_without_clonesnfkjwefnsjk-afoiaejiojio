//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
    int server_fd, new_socket, n;
    struct sockaddr_in server_addr, client_addr;

    // Create socket file descriptor
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the socket address structure
    bzero((char *)&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(server_fd, 5);

    printf("Server listening on port %d\n", PORT);

    while (1) {
        new_socket = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t *)&n);
        if (new_socket < 0) {
            perror("Error accepting connection");
            exit(1);
        }

        printf("Connected to client %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Receive message from client
        bzero((char *)&client_addr, sizeof(client_addr));
        client_addr.sin_family = AF_INET;
        client_addr.sin_port = htons(ntohs(client_addr.sin_port) + 1);
        client_addr.sin_addr.s_addr = INADDR_ANY;
        if (bind(new_socket, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
            perror("Error on binding");
            exit(1);
        }

        printf("New socket created for client %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Receive message from client
        char message[1024];
        bzero(message, sizeof(message));
        n = recv(new_socket, message, sizeof(message), 0);
        if (n < 0) {
            perror("Error receiving message");
            exit(1);
        }
        printf("Message received from client: %s\n", message);

        // Send message to server
        send(server_fd, message, n, 0);

        // Close socket
        close(new_socket);
    }

    return 0;
}