//Falcon-180B DATASET v1.0 Category: Firewall ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS], master_socket, addrlen;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    int opt = 1;
    int max_clients = 0;
    int client_count = 0;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));

    listen(server_socket, 3);

    printf("Server listening on port 8080\n");

    while (1) {
        addrlen = sizeof(struct sockaddr_in);
        client_socket[client_count] = accept(server_socket, (struct sockaddr *)&client_addr[client_count], &addrlen);

        if (client_socket[client_count] == -1) {
            printf("Error accepting connection\n");
            close(client_socket[client_count]);
            continue;
        }

        printf("Client connected: %s:%d\n", inet_ntoa(client_addr[client_count].sin_addr), ntohs(client_addr[client_count].sin_port));

        if (client_count >= MAX_CLIENTS - 1) {
            send(client_socket[client_count], "Server is full. Please try again later.\n", strlen("Server is full. Please try again later.\n"), 0);
            close(client_socket[client_count]);
            continue;
        }

        client_count++;
    }

    return 0;
}