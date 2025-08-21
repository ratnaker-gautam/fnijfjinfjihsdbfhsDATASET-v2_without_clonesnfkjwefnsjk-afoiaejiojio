//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int server_socket, client_socket[MAX_CLIENTS], max_socket, client_length, bytes_received;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    fd_set master_socket, read_socket;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    FD_ZERO(&master_socket);
    FD_ZERO(&read_socket);

    FD_SET(server_socket, &master_socket);
    max_socket = server_socket;

    while (1) {
        read_socket = master_socket;
        if (select(max_socket + 1, &read_socket, NULL, NULL, NULL) == -1) {
            printf("Error with select()\n");
            exit(1);
        }

        for (int i = 0; i <= max_socket; i++) {
            if (FD_ISSET(i, &read_socket)) {
                if (i == server_socket) {
                    client_socket[MAX_CLIENTS - 1] = accept(server_socket, (struct sockaddr *)&client_addr[MAX_CLIENTS - 1], &client_length);
                    FD_SET(client_socket[MAX_CLIENTS - 1], &master_socket);
                    max_socket = client_socket[MAX_CLIENTS - 1];
                    printf("New client connected\n");
                } else {
                    bytes_received = recv(i, buffer, BUFFER_SIZE, 0);
                    if (bytes_received <= 0) {
                        close(i);
                        FD_CLR(i, &master_socket);
                        printf("Client disconnected\n");
                    } else {
                        buffer[bytes_received] = '\0';
                        printf("Received message: %s\n", buffer);
                    }
                }
            }
        }
    }

    return 0;
}