//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: energetic
// Chat Server
// By: Code Ninja

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Maximum clients
#define MAX_CLIENTS 10

// Client structure
typedef struct {
    int sockfd;
    char name[255];
} client_t;

// Array of clients
client_t clients[MAX_CLIENTS];

int main() {
    // Create socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind socket to port
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(sockfd, 10) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept connections
    fd_set readfds;
    int maxfd = sockfd;
    while (1) {
        FD_ZERO(&readfds);
        FD_SET(sockfd, &readfds);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sockfd != -1) {
                FD_SET(clients[i].sockfd, &readfds);
                if (clients[i].sockfd > maxfd) {
                    maxfd = clients[i].sockfd;
                }
            }
        }

        // Select sockets
        int numfds = select(maxfd + 1, &readfds, NULL, NULL, NULL);
        if (numfds == -1) {
            perror("select");
            exit(EXIT_FAILURE);
        }

        // Handle new connection
        if (FD_ISSET(sockfd, &readfds)) {
            struct sockaddr_in addr;
            socklen_t addrlen = sizeof(addr);
            int newsockfd = accept(sockfd, (struct sockaddr *)&addr, &addrlen);
            if (newsockfd == -1) {
                perror("accept");
                continue;
            }

            // Add new client
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (clients[i].sockfd == -1) {
                    clients[i].sockfd = newsockfd;
                    strcpy(clients[i].name, "Anonymous");
                    printf("New client connected: %s\n", inet_ntoa(addr.sin_addr));
                    break;
                }
            }
        }

        // Handle client messages
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (FD_ISSET(clients[i].sockfd, &readfds)) {
                char buffer[255];
                int numbytes = recv(clients[i].sockfd, buffer, sizeof(buffer), 0);
                if (numbytes == -1) {
                    perror("recv");
                    continue;
                } else if (numbytes == 0) {
                    // Client disconnected
                    printf("Client disconnected: %s\n", clients[i].name);
                    close(clients[i].sockfd);
                    clients[i].sockfd = -1;
                    continue;
                }

                // Handle message
                buffer[numbytes] = '\0';
                char *message = strtok(buffer, ":");
                char *payload = strtok(NULL, ":");
                if (strcmp(message, "name") == 0) {
                    // Client changed name
                    strcpy(clients[i].name, payload);
                    printf("Client %s changed name to %s\n", clients[i].name, payload);
                } else if (strcmp(message, "message") == 0) {
                    // Client sent message
                    printf("%s: %s\n", clients[i].name, payload);
                    for (int j = 0; j < MAX_CLIENTS; j++) {
                        if (clients[j].sockfd != -1 && clients[j].sockfd != clients[i].sockfd) {
                            send(clients[j].sockfd, buffer, strlen(buffer), 0);
                        }
                    }
                }
            }
        }
    }

    // Close socket
    close(sockfd);

    return EXIT_SUCCESS;
}