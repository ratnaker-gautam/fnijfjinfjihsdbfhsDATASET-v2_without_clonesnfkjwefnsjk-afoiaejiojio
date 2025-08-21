//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define BUF_SIZE 1024
#define PORT 8080
#define MAX_CLIENTS 10

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS], client_len, i;
    struct sockaddr_in server_addr, client_addr;

    char buffer[BUF_SIZE];

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        for (i = 0; i < MAX_CLIENTS; i++) {
            client_len = sizeof(client_addr);
            if ((client_socket[i] = accept(server_socket, (struct sockaddr *)&client_addr, &client_len)) < 0) {
                printf("Error accepting connection\n");
                exit(1);
            }

            printf("Client connected on socket %d\n", client_socket[i]);

            if (fork() == 0) {
                close(server_socket);
                char *message = "Welcome to the server!";
                send(client_socket[i], message, strlen(message), 0);
                close(client_socket[i]);
                exit(0);
            } else {
                close(client_socket[i]);
            }
        }
    }

    return 0;
}