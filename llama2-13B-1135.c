//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

void handle_client(int sock);
void handle_server(int sock);

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sock, 3);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        if (client_sock == sock) {
            handle_server(client_sock);
        } else {
            handle_client(client_sock);
        }
    }

    return 0;
}

void handle_client(int sock) {
    char buffer[BUFFER_SIZE];
    int n = recv(sock, buffer, BUFFER_SIZE, 0);
    if (n < 0) {
        perror("recv failed");
        exit(1);
    }

    printf("Client: %s\n", buffer);

    char *message = "Hello, client!";
    send(sock, message, strlen(message), 0);
}

void handle_server(int sock) {
    char buffer[BUFFER_SIZE];
    int n = recv(sock, buffer, BUFFER_SIZE, 0);
    if (n < 0) {
        perror("recv failed");
        exit(1);
    }

    printf("Server: %s\n", buffer);

    char *message = "Hello, server!";
    send(sock, message, strlen(message), 0);
}