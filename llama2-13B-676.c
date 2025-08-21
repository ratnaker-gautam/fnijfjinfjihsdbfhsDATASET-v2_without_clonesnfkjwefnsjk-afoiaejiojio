//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

struct chat_server {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
};

void start_server(struct chat_server *server) {
    int ret = socket(AF_INET, SOCK_STREAM, 0);
    if (ret < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    memset(&server->server_addr, 0, sizeof(server->server_addr));
    server->server_addr.sin_family = AF_INET;
    server->server_addr.sin_addr.s_addr = INADDR_ANY;
    server->server_addr.sin_port = htons(PORT);

    ret = bind(server->sock, (struct sockaddr *)&server->server_addr, sizeof(server->server_addr));
    if (ret < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    ret = listen(server->sock, 3);
    if (ret < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server started on port %d\n", PORT);
}

void handle_client(struct chat_server *server, int client_sock) {
    char buffer[BUFFER_SIZE];
    int ret;

    while (1) {
        ret = recv(client_sock, buffer, BUFFER_SIZE, 0);
        if (ret < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        if (ret == 0) {
            printf("Client disconnected\n");
            break;
        }

        printf("Received message: %s\n", buffer);

        ret = send(client_sock, "Hello, client!", 13, 0);
        if (ret < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }
    }
}

int main() {
    struct chat_server server;

    start_server(&server);

    int client_sock = accept(server.sock, NULL, NULL);
    handle_client(&server, client_sock);

    close(client_sock);
    close(server.sock);

    return 0;
}