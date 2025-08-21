//Falcon-180B DATASET v1.0 Category: Chat server ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, new_socket, client_socket[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    int addrlen = sizeof(client_addr[0]);
    int max_fd;
    fd_set master_fds, read_fds;

    memset(client_socket, -1, sizeof(client_socket));
    memset(client_addr, 0, sizeof(client_addr));

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    FD_ZERO(&master_fds);
    FD_SET(server_socket, &master_fds);
    max_fd = server_socket;

    while (1) {
        read_fds = master_fds;
        if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) == -1) {
            printf("Error with select()\n");
            exit(1);
        }

        for (int i = 0; i <= max_fd; i++) {
            if (FD_ISSET(i, &read_fds)) {
                if (i == server_socket) {
                    if ((new_socket = accept(server_socket, (struct sockaddr *)&client_addr[0], (socklen_t*)&addrlen)) == -1) {
                        printf("Error accepting connection\n");
                        exit(1);
                    }

                    for (int j = 0; j < MAX_CLIENTS; j++) {
                        if (client_socket[j] == -1) {
                            client_socket[j] = new_socket;
                            break;
                        }
                    }

                    FD_SET(new_socket, &master_fds);
                    max_fd = max_fd > new_socket? max_fd : new_socket;
                } else {
                    int bytes_received;
                    memset(buffer, 0, BUFFER_SIZE);
                    if ((bytes_received = recv(i, buffer, BUFFER_SIZE, 0)) <= 0) {
                        close(i);
                        FD_CLR(i, &master_fds);
                        for (int j = 0; j < MAX_CLIENTS; j++) {
                            if (client_socket[j] == i) {
                                client_socket[j] = -1;
                                break;
                            }
                        }
                    } else {
                        send(i, buffer, bytes_received, 0);
                    }
                }
            }
        }
    }

    return 0;
}