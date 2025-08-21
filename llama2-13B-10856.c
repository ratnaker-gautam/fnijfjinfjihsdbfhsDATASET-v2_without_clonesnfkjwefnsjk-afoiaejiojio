//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

struct server_info {
    int sock;
    struct sockaddr_in server_addr;
};

struct client_info {
    int sock;
    struct sockaddr_in client_addr;
};

void init_server(struct server_info *server) {
    server->sock = socket(AF_INET, SOCK_STREAM, 0);
    memset(&server->server_addr, 0, sizeof(server->server_addr));
    server->server_addr.sin_family = AF_INET;
    server->server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server->server_addr.sin_addr);
    bind(server->sock, (struct sockaddr *)&server->server_addr, sizeof(server->server_addr));
    listen(server->sock, 3);
}

void handle_client(struct client_info *client) {
    socklen_t client_len = sizeof(client->client_addr);
    int client_sock = accept(client->sock, (struct sockaddr *)&client->client_addr, &client_len);
    char buffer[BUFFER_SIZE];
    read(client_sock, buffer, BUFFER_SIZE);
    printf("Client message: %s\n", buffer);
    send(client_sock, "Hello, client!", 13, 0);
    close(client_sock);
}

int main() {
    struct server_info server;
    init_server(&server);
    struct client_info client;

    while (1) {
        handle_client(&client);
    }

    return 0;
}