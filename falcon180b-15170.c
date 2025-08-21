//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 20
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, new_socket;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    int addrlen;
    char buffer[BUFFER_SIZE];
    int max_clients = 0;
    int client_socket[MAX_CLIENTS];

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is running on port %d\n", PORT);

    while (1) {
        addrlen = sizeof(client_addr);
        if ((new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        if (max_clients >= MAX_CLIENTS) {
            send(new_socket, "Server is full\n", strlen("Server is full\n"), 0);
            close(new_socket);
            continue;
        }

        client_socket[max_clients] = new_socket;
        max_clients++;

        printf("Client connected with IP: %s and port: %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
    }

    return 0;
}