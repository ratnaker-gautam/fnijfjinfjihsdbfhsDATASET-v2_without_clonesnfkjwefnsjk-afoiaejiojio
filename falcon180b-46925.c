//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024
#define PORT 8080
#define SERVER_IP "127.0.0.1"
#define SERVER_PORT "8080"

typedef struct client_info {
    int sock;
    struct sockaddr_in address;
    char username[20];
    char password[20];
} client_info;

client_info clients[MAX_CLIENTS];
int num_clients = 0;

void send_message(int sock, char *message) {
    send(sock, message, strlen(message), 0);
}

void broadcast_message(char *message) {
    for (int i = 0; i < num_clients; i++) {
        send_message(clients[i].sock, message);
    }
}

void handle_client(int sock) {
    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        recv(sock, buffer, BUFFER_SIZE, 0);
        broadcast_message(buffer);
    }
}

int main() {
    int sock, newsock, max_sock;
    struct sockaddr_in server_address, client_address;
    char buffer[BUFFER_SIZE];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &server_address.sin_addr);

    connect(sock, (struct sockaddr *)&server_address, sizeof(server_address));

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        recv(sock, buffer, BUFFER_SIZE, 0);
        printf("Server: %s\n", buffer);
    }

    close(sock);
    return 0;
}