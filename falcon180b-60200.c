//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <signal.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024
#define TRUE 1
#define FALSE 0
#define PORT 8080
#define SERVER_IP "127.0.0.1"

int clients[MAX_CLIENTS];
int num_clients = 0;
int server_socket;
int opt = TRUE;

void broadcast(int sender_socket, char *message) {
    for (int i = 0; i < num_clients; i++) {
        if (clients[i]!= sender_socket) {
            send(clients[i], message, strlen(message), 0);
        }
    }
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    while (TRUE) {
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            close(client_socket);
            break;
        }
        buffer[bytes_received] = '\0';
        broadcast(client_socket, buffer);
    }
    close(client_socket);
}

void handle_signals(int signal) {
    for (int i = 0; i < num_clients; i++) {
        close(clients[i]);
    }
    close(server_socket);
    exit(0);
}

int main() {
    signal(SIGINT, handle_signals);
    signal(SIGTERM, handle_signals);

    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_socket, 5);

    printf("Server listening on port %d\n", PORT);

    while (TRUE) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (num_clients >= MAX_CLIENTS) {
            close(client_socket);
            continue;
        }
        clients[num_clients++] = client_socket;
        printf("Client connected\n");
    }

    return 0;
}