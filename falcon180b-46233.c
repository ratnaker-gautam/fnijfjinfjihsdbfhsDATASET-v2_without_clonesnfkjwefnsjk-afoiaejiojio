//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_REQUEST_SIZE 1024
#define PORT 8080
#define BACKLOG 10
#define TRUE 1
#define FALSE 0

int main(int argc, char *argv[]) {
    int server_socket, client_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_REQUEST_SIZE];
    int addrlen = sizeof(client_addr);
    int opt = 1;

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        if ((new_socket = accept(server_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("New client connected on socket %d\n", new_socket);

        if (fork() == 0) {
            close(server_socket);

            while (TRUE) {
                memset(buffer, 0, MAX_REQUEST_SIZE);
                if (recv(new_socket, buffer, MAX_REQUEST_SIZE, 0) <= 0) {
                    perror("recv");
                    exit(EXIT_FAILURE);
                }

                printf("Client request: %s\n", buffer);

                if (strcmp(buffer, "exit") == 0) {
                    close(new_socket);
                    exit(EXIT_SUCCESS);
                }

                send(new_socket, buffer, strlen(buffer), 0);
            }
        } else {
            close(new_socket);
        }
    }

    return 0;
}