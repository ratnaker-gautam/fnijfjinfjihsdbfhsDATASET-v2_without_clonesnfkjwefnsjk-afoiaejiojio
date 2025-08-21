//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <time.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0
#define PORT "8080"
#define BACKLOG 10
#define MAX_LINE 1024
#define MAX_CLIENTS 10
#define TIMEOUT 10

int main(int argc, char *argv[]) {
    int listen_socket, new_socket, addrlen, client_socket[MAX_CLIENTS], i, max_clients = 0, activity = TRUE;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_LINE];
    fd_set master_fds, read_fds;

    if (argc!= 2) {
        printf("Usage: %s <IP Address>\n", argv[0]);
        exit(1);
    }

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(atoi(PORT));

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(listen_socket, BACKLOG) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    addrlen = sizeof(struct sockaddr_in);

    FD_ZERO(&master_fds);
    FD_ZERO(&read_fds);

    FD_SET(listen_socket, &master_fds);
    max_clients = listen_socket;

    while (activity) {
        read_fds = master_fds;

        if (select(max_clients + 1, &read_fds, NULL, NULL, NULL) == -1) {
            printf("Error with select\n");
            exit(1);
        }

        for (i = 0; i <= max_clients; i++) {
            if (FD_ISSET(i, &read_fds)) {
                if (i == listen_socket) {
                    addrlen = sizeof(struct sockaddr_in);
                    new_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &addrlen);

                    if (new_socket!= -1) {
                        printf("New client connected\n");

                        FD_SET(new_socket, &master_fds);

                        if (new_socket > max_clients) {
                            max_clients = new_socket;
                        }
                    }
                }
                else {
                    memset(buffer, 0, MAX_LINE);
                    if (recv(i, buffer, MAX_LINE, 0) <= 0) {
                        close(i);
                        FD_CLR(i, &master_fds);

                        printf("Client disconnected\n");
                    }
                    else {
                        send(i, buffer, strlen(buffer), 0);
                    }
                }
            }
        }
    }

    close(listen_socket);
    return 0;
}