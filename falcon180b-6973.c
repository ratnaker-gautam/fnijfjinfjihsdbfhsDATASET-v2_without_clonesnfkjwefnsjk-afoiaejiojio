//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT "8080"
#define BACKLOG 10
#define BUF_SIZE 1024

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    char buffer[BUF_SIZE];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1) {
        error_handling("socket failed");
        exit(1);
    }

    setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(atoi(PORT));

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("bind failed");
        exit(1);
    }

    if (listen(listen_socket, BACKLOG) < 0) {
        error_handling("listen");
        exit(1);
    }

    printf("Server listening on port %s\n", PORT);

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        socklen_t addr_size = sizeof(client_addr);

        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &addr_size);

        if (client_socket == -1) {
            error_handling("accept");
            exit(1);
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (recv(client_socket, buffer, BUF_SIZE, 0) > 0) {
            printf("%s", buffer);
        }

        close(client_socket);
    }

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}