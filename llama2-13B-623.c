//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct server_state {
    int sock;
    int clients;
    struct sockaddr_in client_addr;
};

void start_server(int sock) {
    struct server_state *state = malloc(sizeof(struct server_state));
    state->sock = sock;
    state->clients = 0;
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(1);
        }
        state->clients++;
        printf("Client %d connected\n", state->clients);
        serve_client(client_sock, state);
    }
}

void serve_client(int sock, struct server_state *state) {
    char buffer[1024];
    int bytes_read = read(sock, buffer, 1024);
    if (bytes_read < 0) {
        perror("read failed");
        exit(1);
    }
    printf("Client said: %s\n", buffer);
    send(sock, "Hello, client!", 13, 0);
}

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(PORT),
    };
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }
    start_server(sock);
    close(sock);
    return 0;
}