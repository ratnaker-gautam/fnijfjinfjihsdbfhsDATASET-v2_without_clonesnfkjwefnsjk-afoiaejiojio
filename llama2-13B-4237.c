//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 1024

struct knight {
    int sock;
    struct sockaddr_in server;
    char buffer[MAX_CLIENT_LENGTH];
};

void prepare_for_battle(struct knight *knight) {
    knight->sock = socket(AF_INET, SOCK_STREAM, 0);
    if (knight->sock == -1) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }
}

void connect_to_server(struct knight *knight, char *server_address) {
    memset(&knight->server, 0, sizeof(struct sockaddr_in));
    knight->server.sin_family = AF_INET;
    knight->server.sin_port = htons(8080);
    inet_pton(AF_INET, server_address, &knight->server.sin_addr);
    if (connect(knight->sock, (struct sockaddr *)&knight->server, sizeof(struct sockaddr_in)) < 0) {
        perror("connect() failed");
        exit(EXIT_FAILURE);
    }
}

void send_message(struct knight *knight, char *message) {
    send(knight->sock, message, strlen(message), 0);
}

void listen_for_response(struct knight *knight) {
    char buffer[MAX_CLIENT_LENGTH];
    recv(knight->sock, buffer, MAX_CLIENT_LENGTH, 0);
    printf("Received message from server: %s\n", buffer);
}

int main(void) {
    struct knight knight;
    char server_address[] = "127.0.0.1";

    prepare_for_battle(&knight);
    connect_to_server(&knight, server_address);
    send_message(&knight, "Hello, brave server!");
    listen_for_response(&knight);

    return 0;
}