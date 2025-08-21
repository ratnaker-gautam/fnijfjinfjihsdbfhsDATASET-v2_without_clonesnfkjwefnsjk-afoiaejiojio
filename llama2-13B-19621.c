//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct server_args {
    int sock;
    char *host;
    int port;
};

void handle_connection(int sock) {
    char buffer[1024];
    int len = recv(sock, buffer, 1024, 0);
    printf("Client said: %s\n", buffer);
    send(sock, "Hello, client!", 13, 0);
}

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    struct server_args args;
    args.sock = sock;
    args.host = "127.0.0.1";
    args.port = PORT;

    if (bind(sock, (struct sockaddr *)&args.host, sizeof(args.host)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        handle_connection(client_sock);
        close(client_sock);
    }

    return 0;
}