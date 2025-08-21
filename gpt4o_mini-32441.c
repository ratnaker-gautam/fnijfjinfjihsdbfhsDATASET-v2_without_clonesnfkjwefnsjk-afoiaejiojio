//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: immersive
// chat_server.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

void broadcast_message(int sender, const char *message, int *clients, int total_clients) {
    for (int i = 0; i < total_clients; i++) {
        if (clients[i] != -1 && clients[i] != sender) {
            send(clients[i], message, strlen(message), 0);
        }
    }
}

int main() {
    int server_fd, new_socket, clients[MAX_CLIENTS], max_sd, activity;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];
    
    fd_set readfds;

    for (int i = 0; i < MAX_CLIENTS; i++)
        clients[i] = -1;

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Configuring server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Chat server started. Waiting for connections...\n");

    while (1) {
        FD_ZERO(&readfds);
        FD_SET(server_fd, &readfds);
        max_sd = server_fd;

        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i] > 0)
                FD_SET(clients[i], &readfds);
            if (clients[i] > max_sd)
                max_sd = clients[i];
        }

        activity = select(max_sd + 1, &readfds, NULL, NULL, NULL);

        // If something happened on the master socket, then it's an incoming connection
        if (FD_ISSET(server_fd, &readfds)) {
            if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
                perror("accept failed");
                exit(EXIT_FAILURE);
            }

            printf("New connection: socket fd %d, ip %s, port %d\n",
                   new_socket, inet_ntoa(address.sin_addr), ntohs(address.sin_port));

            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (clients[i] == -1) {
                    clients[i] = new_socket;
                    break;
                }
            }
        }

        // Check for IO operation on clients
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (FD_ISSET(clients[i], &readfds)) {
                int valread = read(clients[i], buffer, BUFFER_SIZE);
                if (valread == 0) {
                    // Connection closed
                    printf("Client disconnected: socket fd %d\n", clients[i]);
                    close(clients[i]);
                    clients[i] = -1;
                } else {
                    // Broadcast the message
                    buffer[valread] = '\0';
                    printf("Message from client: %s\n", buffer);
                    broadcast_message(clients[i], buffer, clients, MAX_CLIENTS);
                }
            }
        }
    }

    return 0;
}