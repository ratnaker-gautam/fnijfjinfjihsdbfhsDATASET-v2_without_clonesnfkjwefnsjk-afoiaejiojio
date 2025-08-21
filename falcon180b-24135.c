//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define PORT 8080
#define MAX_CLIENTS 10

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS], master_socket, addrlen;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS], master_addr;
    int opt = 1;
    char buffer[BUFFER_SIZE];
    int num_clients = 0;

    if (argc!= 2) {
        printf("Usage:./proxy_server <port>\n");
        exit(1);
    }

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        addrlen = sizeof(client_addr[num_clients]);
        client_socket[num_clients] = accept(server_socket, (struct sockaddr *)&client_addr[num_clients], &addrlen);
        if (client_socket[num_clients] == -1) {
            printf("Error accepting connection\n");
            exit(1);
        }

        printf("Client connected: %s:%d\n", inet_ntoa(client_addr[num_clients].sin_addr), ntohs(client_addr[num_clients].sin_port));
        num_clients++;

        if (num_clients == MAX_CLIENTS) {
            printf("Maximum number of clients reached\n");
            exit(1);
        }
    }

    return 0;
}