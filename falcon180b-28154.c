//Falcon-180B DATASET v1.0 Category: Networking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 5
#define MAX_CLIENTS 10

int main() {
    int master_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (master_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(master_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        close(master_socket);
        exit(2);
    }

    if (listen(master_socket, BACKLOG) == -1) {
        printf("Error listening on socket\n");
        close(master_socket);
        exit(3);
    }

    printf("Server started on port %d\n", PORT);

    int client_sockets[MAX_CLIENTS];
    int num_clients = 0;

    while (1) {
        int new_socket = accept(master_socket, NULL, NULL);
        if (new_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        if (num_clients >= MAX_CLIENTS) {
            close(new_socket);
            printf("Server is full. Cannot accept any more connections.\n");
            continue;
        }

        client_sockets[num_clients] = new_socket;
        num_clients++;

        printf("New client connected. Total clients: %d\n", num_clients);

        if (fork() == 0) {
            close(master_socket);
            char buffer[1024];
            while (1) {
                memset(buffer, 0, sizeof(buffer));
                int bytes_received = recv(client_sockets[num_clients - 1], buffer, sizeof(buffer), 0);
                if (bytes_received <= 0) {
                    close(client_sockets[num_clients - 1]);
                    exit(0);
                }

                printf("Client %d sent: %s\n", num_clients - 1, buffer);

                if (send(client_sockets[num_clients - 1], buffer, strlen(buffer), 0) == -1) {
                    close(client_sockets[num_clients - 1]);
                    exit(0);
                }
            }
        }
    }

    return 0;
}