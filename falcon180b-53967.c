//Falcon-180B DATASET v1.0 Category: Chat server ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_MSG_SIZE 1024

int main() {
    int server_socket, client_socket[MAX_CLIENTS], max_socket;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[MAX_MSG_SIZE];
    int addrlen;
    int i;

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "0.0.0.0", &server_addr.sin_addr);

    // Bind socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for connections
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept new connections
        addrlen = sizeof(client_addr[0]);
        max_socket = 0;
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i] == 0) {
                if ((client_socket[i] = accept(server_socket, (struct sockaddr *)&client_addr[i], (socklen_t *)&addrlen)) == -1) {
                    printf("Error accepting connection\n");
                    exit(1);
                }
                else {
                    printf("Client %d connected\n", i);
                }
            }
        }

        // Handle messages from clients
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i] > 0) {
                memset(buffer, 0, MAX_MSG_SIZE);
                if ((recv(client_socket[i], buffer, MAX_MSG_SIZE, 0)) == 0) {
                    // Client disconnected
                    close(client_socket[i]);
                    client_socket[i] = 0;
                    printf("Client %d disconnected\n", i);
                }
                else {
                    // Send message to all clients
                    for (int j = 0; j < MAX_CLIENTS; j++) {
                        if (client_socket[j] > 0) {
                            send(client_socket[j], buffer, strlen(buffer), 0);
                        }
                    }
                }
            }
        }
    }

    return 0;
}