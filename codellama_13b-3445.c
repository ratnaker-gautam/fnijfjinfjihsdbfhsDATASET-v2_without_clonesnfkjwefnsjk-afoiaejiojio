//Code Llama-13B DATASET v1.0 Category: Online Examination System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    // Create a socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(server_fd, MAX_CLIENTS);

    while (1) {
        printf("Waiting for incoming connections...\n");
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);

        if (client_fd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Connection established with %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            // Receive message from client
            int n = read(client_fd, buffer, BUFFER_SIZE);
            if (n < 0) {
                perror("read failed");
                exit(EXIT_FAILURE);
            }

            // Check if client has disconnected
            if (n == 0) {
                printf("Client has disconnected\n");
                break;
            }

            // Echo the message back to the client
            if (send(client_fd, buffer, n, 0) < 0) {
                perror("send failed");
                exit(EXIT_FAILURE);
            }
        }

        // Close the connection
        close(client_fd);
    }

    // Close the socket
    close(server_fd);

    return 0;
}