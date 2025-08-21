//Falcon-180B DATASET v1.0 Category: Networking ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    int opt = 1;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    int max_clients = MAX_CLIENTS;
    int client_sockets[MAX_CLIENTS];
    int master_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (master_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(12345);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(master_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(master_socket, max_clients) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        printf("Waiting for client connection...\n");
        memset(buffer, 0, BUFFER_SIZE);
        if (recv(master_socket, buffer, BUFFER_SIZE, 0) < 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        if (strncmp(buffer, "HELLO", 5) == 0) {
            printf("Client connected\n");
            for (int i = 0; i < max_clients; i++) {
                if (client_sockets[i] == -1) {
                    client_socket = accept(master_socket, (struct sockaddr *)&client_addr, &addrlen);
                    client_sockets[i] = client_socket;
                    printf("Client %d connected\n", i+1);
                    break;
                }
            }
        } else if (strncmp(buffer, "BYE", 3) == 0) {
            printf("Client disconnected\n");
            for (int i = 0; i < max_clients; i++) {
                if (client_sockets[i]!= -1) {
                    if (close(client_sockets[i]) < 0) {
                        printf("Error closing socket\n");
                        exit(1);
                    }
                    client_sockets[i] = -1;
                    printf("Client %d disconnected\n", i+1);
                    break;
                }
            }
        } else {
            printf("Invalid command\n");
        }
    }

    return 0;
}