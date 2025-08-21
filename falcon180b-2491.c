//Falcon-180B DATASET v1.0 Category: Text-Based Adventure Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define MAX_CLIENTS 10
#define PORT 8080
#define BACKLOG 5

int clients[MAX_CLIENTS];
int num_clients = 0;
int max_clients = 0;
int master_socket = 0;

void broadcast(int sender_socket, char* message) {
    for (int i = 0; i < num_clients; i++) {
        if (clients[i]!= sender_socket) {
            send(clients[i], message, strlen(message), 0);
        }
    }
}

void handle_client(int client_socket) {
    char buffer[1024];
    while (TRUE) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
        if (bytes_received <= 0) {
            close(client_socket);
            clients[num_clients - 1] = 0;
            num_clients--;
            break;
        }
        broadcast(client_socket, buffer);
    }
}

int main() {
    int opt = TRUE;
    int master_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    bind(master_socket, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(master_socket, BACKLOG);

    while (opt) {
        int client_socket = accept(master_socket, NULL, NULL);
        if (num_clients >= max_clients) {
            send(client_socket, "Server is full. Please try again later.\n", 51, 0);
            close(client_socket);
        } else {
            clients[num_clients] = client_socket;
            num_clients++;
            max_clients = num_clients;
            printf("Client %d connected.\n", num_clients - 1);
            fflush(stdout);
        }
    }

    close(master_socket);
    return 0;
}