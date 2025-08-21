//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_SERVER_LEN 1024

struct knight {
    int sock;
    struct sockaddr_in server;
    char client_name[MAX_CLIENT_LEN];
};

void init_knight(struct knight *knight) {
    knight->sock = socket(AF_INET, SOCK_STREAM, 0);
    memset(&knight->server, 0, sizeof(struct sockaddr_in));
    knight->server.sin_family = AF_INET;
    knight->server.sin_addr.s_addr = INADDR_ANY;
    knight->server.sin_port = htons(1234);
}

void listen_for_connections(struct knight *knight) {
    listen(knight->sock, 3);
}

void accept_connection(struct knight *knight) {
    socklen_t client_len = sizeof(struct sockaddr_in);
    struct sockaddr_in client;
    int client_sock = accept(knight->sock, (struct sockaddr *)&client, &client_len);
    printf("New connection from %s\n", inet_ntoa(client.sin_addr));
}

void send_message(struct knight *knight, char *message) {
    send(knight->sock, message, strlen(message), 0);
}

void receive_message(struct knight *knight, char *message) {
    recv(knight->sock, message, MAX_CLIENT_LEN, 0);
}

int main() {
    struct knight knight;
    init_knight(&knight);
    listen_for_connections(&knight);
    char message[MAX_CLIENT_LEN];
    while (1) {
        accept_connection(&knight);
        send_message(&knight, "Welcome, brave knight!");
        receive_message(&knight, message);
        printf("Client says: %s\n", message);
    }
    return 0;
}