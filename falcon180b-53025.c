//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int server_socket, client_socket[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    int opt = 1;
    int addrlen = sizeof(struct sockaddr_in);
    char buffer[BUFFER_SIZE];
    int max_fd, client_fd;
    fd_set master_fds, read_fds;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    FD_ZERO(&master_fds);
    FD_ZERO(&read_fds);

    FD_SET(server_socket, &master_fds);
    max_fd = server_socket;

    while (1) {
        read_fds = master_fds;

        if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) == -1) {
            printf("Error with select\n");
            exit(1);
        }

        for (client_fd = 0; client_fd <= max_fd; client_fd++) {
            if (FD_ISSET(client_fd, &read_fds)) {
                if (client_fd == server_socket) {
                    addrlen = sizeof(struct sockaddr_in);
                    if ((client_socket[client_fd] = accept(server_socket, (struct sockaddr *)&client_addr[client_fd], &addrlen)) == -1) {
                        printf("Error accepting connection\n");
                        exit(1);
                    }
                    FD_SET(client_socket[client_fd], &master_fds);
                    max_fd = client_socket[client_fd];
                    printf("Client %d connected\n", client_fd);
                } else {
                    if ((recv(client_socket[client_fd], buffer, BUFFER_SIZE, 0)) <= 0) {
                        close(client_socket[client_fd]);
                        FD_CLR(client_socket[client_fd], &master_fds);
                        printf("Client %d disconnected\n", client_fd);
                    } else {
                        send(client_socket[client_fd], buffer, strlen(buffer), 0);
                    }
                }
            }
        }
    }

    return 0;
}