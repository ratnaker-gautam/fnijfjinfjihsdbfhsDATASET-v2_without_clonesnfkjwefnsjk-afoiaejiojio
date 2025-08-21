//Falcon-180B DATASET v1.0 Category: Chat server ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define BUF_SIZE 1024
#define PORT 8080

int main() {
    int server_socket, client_socket, addrlen, new_socket, max_clients = 5, sd;
    int opt = 1;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUF_SIZE];
    fd_set readfds;

    FD_ZERO(&readfds);
    FD_SET(0, &readfds);
    FD_SET(server_socket, &readfds);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, max_clients) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    addrlen = sizeof(client_addr);
    puts("Server is listening...");

    while (1) {
        FD_ZERO(&readfds);
        FD_SET(0, &readfds);
        FD_SET(server_socket, &readfds);

        select(FD_SETSIZE, &readfds, NULL, NULL, NULL);

        if (FD_ISSET(0, &readfds)) {
            fgets(buffer, BUF_SIZE, stdin);
            send(sd, buffer, strlen(buffer), 0);
        }

        if (FD_ISSET(server_socket, &readfds)) {
            new_socket = accept(server_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);

            if (new_socket < 0) {
                perror("accept");
                exit(EXIT_FAILURE);
            }

            if (sd >= 0) {
                close(sd);
            }

            sd = new_socket;

            FD_SET(sd, &readfds);

            puts("New client connected");
        }
    }

    return 0;
}