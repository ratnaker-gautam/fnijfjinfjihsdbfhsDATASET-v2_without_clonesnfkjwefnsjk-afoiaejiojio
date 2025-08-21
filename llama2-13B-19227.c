//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void recv_data(int sock);
void send_data(int sock, char *message);
void handle_connection(int sock);
void close_connection(int sock);

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sock, 3);

    printf("Listening for connections...\n");

    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept failed");
        exit(1);
    }

    recv_data(client_sock);

    close(client_sock);

    return 0;
}

void recv_data(int sock) {
    char buffer[1024];
    int len = recv(sock, buffer, 1024, 0);
    if (len < 0) {
        perror("recv failed");
        exit(1);
    }

    printf("Received message: %s\n", buffer);

    send_data(sock, "Hello, client!");

    recv_data(sock);
}

void send_data(int sock, char *message) {
    int len = send(sock, message, strlen(message), 0);
    if (len < 0) {
        perror("send failed");
        exit(1);
    }

    printf("Sent message: %s\n", message);
}

void handle_connection(int sock) {
    char buffer[1024];
    int len = recv(sock, buffer, 1024, 0);
    if (len < 0) {
        perror("recv failed");
        exit(1);
    }

    printf("Received message: %s\n", buffer);

    send_data(sock, "Hello, server!");

    close_connection(sock);
}

void close_connection(int sock) {
    close(sock);
}