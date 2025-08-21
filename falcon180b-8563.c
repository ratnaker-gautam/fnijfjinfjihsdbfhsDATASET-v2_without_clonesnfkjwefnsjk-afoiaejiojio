//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 10

int main(int argc, char *argv[]) {
    int master_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_size;
    int opt = 1;

    if ((master_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(master_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(master_socket, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is running on port %d\n", PORT);

    while (1) {
        client_size = sizeof(client_addr);
        if ((client_socket = accept(master_socket, (struct sockaddr *)&client_addr, &client_size)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        if (send(client_socket, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0) < 0) {
            perror("send");
            exit(EXIT_FAILURE);
        }

        close(client_socket);
    }

    return 0;
}