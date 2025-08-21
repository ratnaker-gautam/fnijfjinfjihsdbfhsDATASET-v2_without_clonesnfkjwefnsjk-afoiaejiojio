//Falcon-180B DATASET v1.0 Category: Networking ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

// Struct to hold client socket information
typedef struct {
    int sock;
    struct sockaddr_in addr;
} client_t;

// Array to hold all client sockets
client_t clients[MAX_CLIENTS];
int num_clients = 0;

// Function to broadcast message to all clients
void broadcast_message(int sender_sock, char* message) {
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].sock!= sender_sock) {
            send(clients[i].sock, message, strlen(message), 0);
        }
    }
}

// Function to handle individual client connections
void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_sock, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            close(client_sock);
            break;
        }
        broadcast_message(client_sock, buffer);
    }
}

// Main function to start server and listen for connections
int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "0.0.0.0", &server_addr.sin_addr);

    if (bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(server_sock, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Server started on port 8080\n");

    while (1) {
        struct sockaddr_in client_addr;
        memset(&client_addr, 0, sizeof(client_addr));
        socklen_t client_size = sizeof(client_addr);
        int client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &client_size);

        if (client_sock == -1) {
            perror("accept");
        } else {
            int i;
            for (i = 0; i < num_clients; i++) {
                if (clients[i].sock == -1) {
                    clients[i].sock = client_sock;
                    clients[i].addr = client_addr;
                    num_clients++;
                    break;
                }
            }

            if (i == num_clients) {
                printf("Maximum number of clients reached\n");
                close(client_sock);
            } else {
                printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
            }
        }
    }

    return 0;
}