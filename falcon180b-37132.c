//Falcon-180B DATASET v1.0 Category: Chat server ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_MSG_SIZE 1024

int main() {
    int server_socket, client_socket[MAX_CLIENTS], max_socket = 0;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char message[MAX_MSG_SIZE];
    int addrlen = sizeof(client_addr[0]);
    int i = 0;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        printf("Waiting for client to connect...\n");
        if ((client_socket[max_socket] = accept(server_socket, (struct sockaddr*)&client_addr[max_socket], &addrlen)) == -1) {
            printf("Error accepting connection\n");
            exit(1);
        }
        printf("Client connected on socket %d\n", client_socket[max_socket]);
        max_socket++;
        if (max_socket >= MAX_CLIENTS) {
            printf("Maximum number of clients reached\n");
            exit(1);
        }
    }

    for (i = 0; i <= max_socket; i++) {
        if (client_socket[i]!= -1) {
            close(client_socket[i]);
        }
    }

    return 0;
}