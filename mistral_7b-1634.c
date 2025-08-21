//MISTRAL-7B DATASET v1.0 Category: Chat server ; Style: complete
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 5

typedef struct {
    int client_socket;
    struct sockaddr_in client_address;
} client_data;

client_data clients[MAX_CLIENTS];
int num_clients = 0;

void handle_client(int client_socket, struct sockaddr_in client_address) {
    char buffer[BUFFER_SIZE];
    int message_size;

    printf("New client connected: %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));

    while (true) {
        message_size = recv(client_socket, buffer, BUFFER_SIZE, 0);

        if (message_size <= 0) {
            close(client_socket);
            printf("Client disconnected: %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));
            break;
        }

        printf("Message received: %s\n", buffer);

        for (int i = 0; i < num_clients; i++) {
            if (clients[i].client_socket != client_socket) {
                send(clients[i].client_socket, buffer, message_size, 0);
            }
        }

        memset(buffer, 0, BUFFER_SIZE);
    }

    for (int i = 0; i < num_clients; i++) {
        if (clients[i].client_socket == client_socket) {
            clients[i].client_socket = -1;
            num_clients--;
            break;
        }
    }
}

int main() {
    int server_socket, new_socket;
    struct sockaddr_in server_address, client_address;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address));

    listen(server_socket, MAX_CLIENTS);

    printf("Server started on port %d\n", PORT);

    while (true) {
        new_socket = accept(server_socket, (struct sockaddr *)&client_address, NULL);

        for (int i = 0; i < MAX_CLIENTS && num_clients < MAX_CLIENTS; i++) {
            if (clients[i].client_socket < 0) {
                clients[i].client_socket = new_socket;
                clients[i].client_address = client_address;
                handle_client(new_socket, client_address);
                break;
            }
        }
    }

    close(server_socket);

    return 0;
}