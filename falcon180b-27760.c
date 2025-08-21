//Falcon-180B DATASET v1.0 Category: Recursive ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int clients[MAX_CLIENTS];
int client_count;
int master_socket;
int port;
char *message;

void send_message(int client_socket, char *message) {
    send(client_socket, message, strlen(message), 0);
}

void send_message_to_all(char *message) {
    for (int i = 0; i < client_count; i++) {
        send_message(clients[i], message);
    }
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            break;
        }
        send_message_to_all(buffer);
    }
    close(client_socket);
}

int main(int argc, char *argv[]) {
    srand(time(0));
    port = rand() % 10000 + 10000;
    printf("Server listening on port %d\n", port);
    master_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(port);
    bind(master_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(master_socket, 10);
    printf("Waiting for clients...\n");
    while (1) {
        int client_socket = accept(master_socket, NULL, NULL);
        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }
        printf("Client connected\n");
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i] == 0) {
                clients[i] = client_socket;
                client_count++;
                break;
            }
        }
        if (client_count == MAX_CLIENTS) {
            send_message(client_socket, "Server is full. Try again later.\n");
            close(client_socket);
        }
    }
    return 0;
}