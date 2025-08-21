//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

// Struct to hold client socket information
typedef struct {
    int sock;
    char ip[INET_ADDRSTRLEN];
    int port;
} client_t;

// Array to hold all connected clients
client_t clients[MAX_CLIENTS];
int num_clients = 0;

// Function to broadcast message to all connected clients
void broadcast(int sender_sock, char* message) {
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].sock!= sender_sock) {
            send(clients[i].sock, message, strlen(message), 0);
        }
    }
}

// Function to handle each client connection
void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_sock, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            break;
        }
        broadcast(client_sock, buffer);
    }
    close(client_sock);
    num_clients--;
}

// Main function to start the web server
int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "0.0.0.0", &server_addr.sin_addr);

    if (bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        return 1;
    }

    if (listen(server_sock, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        return 1;
    }

    printf("Web server started on port 8080\n");

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t addr_size = sizeof(client_addr);
        int client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &addr_size);

        if (client_sock == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        if (num_clients >= MAX_CLIENTS) {
            send(client_sock, "Server full\n", 11, 0);
            close(client_sock);
            continue;
        }

        inet_ntop(AF_INET, &client_addr.sin_addr, clients[num_clients].ip, INET_ADDRSTRLEN);
        clients[num_clients].sock = client_sock;
        clients[num_clients].port = ntohs(client_addr.sin_port);
        num_clients++;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, (void*)handle_client, (void*)&client_sock);
    }

    return 0;
}