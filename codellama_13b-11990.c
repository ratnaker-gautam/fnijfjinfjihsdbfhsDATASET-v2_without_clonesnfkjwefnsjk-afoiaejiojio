//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: genius
/*
 * Genius Chat Server Example
 *
 * This program is an example of a chat server in C. It uses the select() system call to
 * handle multiple connections simultaneously and the send() and recv() functions to
 * send and receive messages.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CONNECTIONS 10

int main(int argc, char *argv[]) {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];
    fd_set read_fds;
    int i, max_fd;

    // Create a socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    while (1) {
        printf("Waiting for incoming connection...\n");
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        printf("Incoming connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Add the client socket to the read set
        FD_ZERO(&read_fds);
        FD_SET(client_fd, &read_fds);
        max_fd = client_fd;

        // Read messages from the client socket
        while (1) {
            memset(buffer, 0, sizeof(buffer));
            if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) < 0) {
                perror("select");
                exit(EXIT_FAILURE);
            }
            for (i = 0; i <= max_fd; i++) {
                if (FD_ISSET(i, &read_fds)) {
                    if (i == client_fd) {
                        if (recv(i, buffer, sizeof(buffer), 0) < 0) {
                            perror("recv");
                            exit(EXIT_FAILURE);
                        }
                        printf("Received message from client: %s\n", buffer);
                        if (strcmp(buffer, "quit") == 0) {
                            printf("Client has disconnected\n");
                            FD_CLR(client_fd, &read_fds);
                            close(client_fd);
                            break;
                        }
                    } else {
                        printf("Received message from another client\n");
                    }
                }
            }
        }
    }

    close(server_fd);
    return 0;
}