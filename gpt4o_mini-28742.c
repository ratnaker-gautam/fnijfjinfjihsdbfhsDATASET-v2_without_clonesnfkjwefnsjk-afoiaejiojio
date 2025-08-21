//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: future-proof
// chat_server.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/types.h>
#include <errno.h>

#define SOCKET_PATH "/tmp/chat_socket"
#define BUFFER_SIZE 256

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void setup_socket(int *sockfd) {
    struct sockaddr_un srv_addr;

    if ((*sockfd = socket(AF_UNIX, SOCK_STREAM, 0)) == -1)
        handle_error("socket");

    memset(&srv_addr, 0, sizeof(srv_addr));
    srv_addr.sun_family = AF_UNIX;
    strncpy(srv_addr.sun_path, SOCKET_PATH, sizeof(srv_addr.sun_path) - 1);

    unlink(SOCKET_PATH); // Avoid "Address already in use" error

    if (bind(*sockfd, (struct sockaddr*)&srv_addr, sizeof(srv_addr)) == -1)
        handle_error("bind");

    if (listen(*sockfd, 1) == -1)
        handle_error("listen");
}

void chat(int client_sock) {
    char buffer[BUFFER_SIZE];
    ssize_t num_bytes;

    while (1) {
        num_bytes = recv(client_sock, buffer, sizeof(buffer) - 1, 0);
        if (num_bytes <= 0) {
            if (num_bytes == 0) {
                printf("Client disconnected.\n");
            } else {
                handle_error("recv");
            }
            break;
        }

        buffer[num_bytes] = '\0'; // Null-terminate the received data
        printf("Client: %s\n", buffer);

        printf("You: ");
        fgets(buffer, BUFFER_SIZE, stdin);
        send(client_sock, buffer, strlen(buffer), 0);
    }
}

int main() {
    int server_sock;
    int client_sock;
    struct sockaddr_un cli_addr;
    socklen_t cli_len = sizeof(cli_addr);

    setup_socket(&server_sock);

    printf("Server is waiting for a client to connect...\n");
    if ((client_sock = accept(server_sock, (struct sockaddr*)&cli_addr, &cli_len)) == -1)
        handle_error("accept");

    printf("Client connected.\n");
    chat(client_sock);

    close(client_sock);
    close(server_sock);
    unlink(SOCKET_PATH);
    return 0;
}