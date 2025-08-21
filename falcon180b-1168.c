//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <sys/select.h>

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    int max_clients = 10;
    int opt = 1;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);
    fd_set readfds;

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_socket, max_clients) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    FD_ZERO(&readfds);
    FD_SET(listen_socket, &readfds);

    while (1) {
        int max_sd = listen_socket;

        if (select(max_sd + 1, &readfds, NULL, NULL, NULL) == -1) {
            perror("select");
            exit(EXIT_FAILURE);
        }

        for (int i = 0; i <= max_sd; i++) {
            if (FD_ISSET(i, &readfds)) {
                if (i == listen_socket) {
                    client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &addrlen);

                    if (client_socket == -1) {
                        perror("accept");
                        exit(EXIT_FAILURE);
                    }

                    FD_SET(client_socket, &readfds);
                    max_sd = client_socket;
                } else {
                    char buffer[1024];
                    int bytes_received = recv(i, buffer, sizeof(buffer), 0);

                    if (bytes_received <= 0) {
                        close(i);
                        FD_CLR(i, &readfds);
                    } else {
                        send(i, buffer, bytes_received, 0);
                    }
                }
            }
        }
    }

    return 0;
}