//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <unistd.h>
#include <errno.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int clients[MAX_CLIENTS][2];
int num_clients = 0;

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_received;

    while ((bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0)) > 0) {
        printf("Client %d sent: %s\n", client_socket, buffer);
    }

    close(client_socket);
}

void accept_connections() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5000);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        int client_socket;
        socklen_t client_size = sizeof(struct sockaddr_in);

        if ((client_socket = accept(server_socket, (struct sockaddr *)&clients[num_clients][0], &client_size)) == -1) {
            printf("Error accepting connection\n");
            exit(1);
        }

        printf("Client %d connected\n", client_socket);

        num_clients++;

        if (num_clients >= MAX_CLIENTS) {
            printf("Maximum number of clients reached\n");
            exit(1);
        }
    }
}

int main() {
    printf("Starting QoS monitor...\n");

    accept_connections();

    return 0;
}