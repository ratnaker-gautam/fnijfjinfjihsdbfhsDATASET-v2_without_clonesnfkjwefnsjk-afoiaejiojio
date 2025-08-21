//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#define PORT 8080

struct server_state {
    int sock;
    socklen_t cli_len;
    struct sockaddr_in client;
};

void handle_request(int sock, struct sockaddr_in *client) {
    char buffer[1024];
    int nread;
    int nwritten;

    printf("Received request from %s\n", inet_ntoa(client->sin_addr));

    // Read request
    nread = recv(sock, buffer, 1024, 0);
    if (nread < 0) {
        perror("recv");
        exit(1);
    }

    // Process request
    if (strcmp(buffer, "GET /") == 0) {
        printf("Hello, world!\n");
    } else if (strcmp(buffer, "GET /echo") == 0) {
        char *echo = getenv("ECHO_REQUEST");
        if (echo) {
            printf("%s\n", echo);
        }
    } else {
        printf("Unsupported request\n");
    }

    // Send response
    nwritten = send(sock, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n", 33, 0);
    if (nwritten < 0) {
        perror("send");
        exit(1);
    }

    close(sock);
}

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    struct server_state state;
    state.sock = sock;
    state.cli_len = sizeof(struct sockaddr_in);

    while (1) {
        int client_sock = accept(sock, (struct sockaddr *)&state.client, &state.cli_len);
        if (client_sock < 0) {
            perror("accept");
            exit(1);
        }

        handle_request(client_sock, &state.client);

        close(client_sock);
    }

    return 0;
}