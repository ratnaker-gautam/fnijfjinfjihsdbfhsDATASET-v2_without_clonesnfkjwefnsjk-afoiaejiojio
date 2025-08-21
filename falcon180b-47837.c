//Falcon-180B DATASET v1.0 Category: Chat server ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <time.h>
#include <signal.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int listen_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUF_SIZE];
    int addr_len;
    int opt = TRUE;
    int client_count = 0;
    char *message = "Chat server is shocked!\n";

    if ((listen_sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_sock, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Chat server is listening on port %d\n", PORT);

    while (TRUE) {
        addr_len = sizeof(client_addr);
        if ((client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        client_count++;
        printf("Client %d connected\n", client_count);

        send(client_sock, message, strlen(message), 0);
        close(client_sock);
    }

    return 0;
}