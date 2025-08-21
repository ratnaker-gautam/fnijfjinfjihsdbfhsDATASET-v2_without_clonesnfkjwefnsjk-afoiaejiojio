//GEMINI-pro DATASET v1.0 Category: System administration ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_MSG_SIZE 1024

struct client {
    int sockfd;
    char name[32];
};

struct server {
    int sockfd;
    struct client clients[MAX_CLIENTS];
    int num_clients;
};

void server_loop(struct server *server) {
    while (1) {
        // Wait for a client to connect
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int new_sockfd = accept(server->sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (new_sockfd < 0) {
            perror("accept");
            continue;
        }

        // Add the new client to the list of clients
        if (server->num_clients >= MAX_CLIENTS) {
            printf("Too many clients connected\n");
            close(new_sockfd);
            continue;
        }

        struct client new_client;
        new_client.sockfd = new_sockfd;
        inet_ntop(AF_INET, &client_addr.sin_addr, new_client.name, sizeof(new_client.name));
        server->clients[server->num_clients++] = new_client;

        // Send a welcome message to the new client
        char welcome_msg[] = "Welcome to the chat server!\n";
        send(new_sockfd, welcome_msg, strlen(welcome_msg), 0);

        // Fork a new process to handle the client
        if (fork() == 0) {
            // Child process: handle the client
            while (1) {
                // Receive a message from the client
                char msg[MAX_MSG_SIZE];
                int bytes_received = recv(new_sockfd, msg, sizeof(msg), 0);
                if (bytes_received <= 0) {
                    // Client disconnected
                    close(new_sockfd);
                    exit(0);
                }

                // Process the message
                if (strncmp(msg, "/quit", 5) == 0) {
                    // Client wants to quit
                    close(new_sockfd);
                    exit(0);
                } else {
                    // Send the message to all other clients
                    for (int i = 0; i < server->num_clients; i++) {
                        if (server->clients[i].sockfd != new_sockfd) {
                            char send_msg[MAX_MSG_SIZE];
                            sprintf(send_msg, "%s: %s", new_client.name, msg);
                            send(server->clients[i].sockfd, send_msg, strlen(send_msg), 0);
                        }
                    }
                }
            }
        }
    }
}

int main() {
    // Create the server socket
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return 1;
    }

    if (listen(sockfd, MAX_CLIENTS) < 0) {
        perror("listen");
        return 1;
    }

    // Create the server struct
    struct server server;
    server.sockfd = sockfd;
    server.num_clients = 0;

    // Start the server loop
    server_loop(&server);

    // Close the server socket
    close(sockfd);

    return 0;
}