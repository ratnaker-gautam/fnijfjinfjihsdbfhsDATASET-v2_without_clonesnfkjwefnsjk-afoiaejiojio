//MISTRAL-7B DATASET v1.0 Category: Chat server ; Style: active
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

typedef struct {
    int client_socket;
    struct sockaddr_in client_address;
} client_data;

client_data clients[MAX_CLIENTS];
int client_count = 0;

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int read_size;

    while ((read_size = recv(client_socket, buffer, BUFFER_SIZE, 0)) > 0) {
        printf("Client %d: %s", clients[client_count].client_socket, buffer);

        for (int i = 0; i < client_count; i++) {
            if (clients[i].client_socket != client_socket) {
                send(clients[i].client_socket, buffer, read_size, 0);
            }
        }
    }

    close(client_socket);

    for (int i = 0; i < client_count; i++) {
        if (clients[i].client_socket == client_socket) {
            memmove(&clients[i], &clients[i + 1], sizeof(client_data) * (client_count - i - 1));
            client_count--;
            break;
        }
    }
}

int main() {
    int server_socket, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port %d\n", PORT);

    while ((new_socket = accept(server_socket, (struct sockaddr *)&address, (socklen_t *)&addrlen))) {
        printf("New client connected: %s:%d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        clients[client_count].client_socket = new_socket;
        clients[client_count].client_address = address;
        client_count++;

        handle_client(new_socket);
    }

    close(server_socket);

    return 0;
}