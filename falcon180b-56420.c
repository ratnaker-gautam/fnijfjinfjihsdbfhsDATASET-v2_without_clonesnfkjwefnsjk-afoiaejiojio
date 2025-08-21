//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define MAX_CLIENT_NUM 10
#define BUFFER_SIZE 1024

int main() {
    int server_socket, client_socket[MAX_CLIENT_NUM], opt = 1;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENT_NUM];
    char buffer[BUFFER_SIZE];
    int addrlen = sizeof(client_addr[0]);
    int max_sd, sd;
    fd_set master, readfds;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVER_PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, MAX_CLIENT_NUM) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    FD_ZERO(&master);
    FD_ZERO(&readfds);

    FD_SET(server_socket, &master);
    max_sd = server_socket;

    for (sd = 0; sd < MAX_CLIENT_NUM; sd++) {
        if ((client_socket[sd] = accept(server_socket, (struct sockaddr *)&client_addr[sd], (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        FD_SET(client_socket[sd], &master);
        if (client_socket[sd] > max_sd) {
            max_sd = client_socket[sd];
        }
    }

    while (1) {
        readfds = master;
        if (select(max_sd + 1, &readfds, NULL, NULL, NULL) < 0) {
            perror("select");
            exit(EXIT_FAILURE);
        }

        for (sd = 0; sd <= max_sd; sd++) {
            if (FD_ISSET(sd, &readfds)) {
                if (sd == server_socket) {
                    while (1) {
                        if ((recv(server_socket, buffer, BUFFER_SIZE, 0)) <= 0) {
                            perror("recv");
                            exit(EXIT_FAILURE);
                        }

                        send(sd, buffer, strlen(buffer), 0);
                    }
                } else {
                    while (1) {
                        if ((recv(client_socket[sd], buffer, BUFFER_SIZE, 0)) <= 0) {
                            perror("recv");
                            exit(EXIT_FAILURE);
                        }

                        send(sd, buffer, strlen(buffer), 0);
                    }
                }
            }
        }
    }

    return 0;
}