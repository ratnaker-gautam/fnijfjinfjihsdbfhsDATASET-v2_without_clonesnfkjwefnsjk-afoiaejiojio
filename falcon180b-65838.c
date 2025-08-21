//Falcon-180B DATASET v1.0 Category: Networking ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <errno.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int server_socket, client_socket[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    socklen_t client_addr_size;
    char buffer[BUFFER_SIZE];

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "0.0.0.0", &server_addr.sin_addr);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server listening on port 8080\n");

    while (1) {
        for (int i = 0; i < MAX_CLIENTS; i++) {
            client_addr_size = sizeof(client_addr[i]);
            if ((client_socket[i] = accept(server_socket, (struct sockaddr *)&client_addr[i], &client_addr_size)) == -1) {
                printf("Error accepting connection\n");
                exit(1);
            }

            printf("Client connected: %s:%d\n", inet_ntoa(client_addr[i].sin_addr), ntohs(client_addr[i].sin_port));
        }

        char *message = "Hello from the server!";
        send(client_socket[0], message, strlen(message), 0);
    }

    return 0;
}