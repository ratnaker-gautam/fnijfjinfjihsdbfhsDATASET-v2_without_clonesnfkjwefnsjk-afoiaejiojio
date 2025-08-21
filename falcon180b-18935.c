//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    int server_fd, client_fd, addrlen, new_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1025];
    pid_t childpid;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    addrlen = sizeof(client_addr);
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        printf("New connection\n");
        childpid = fork();
        if (childpid < 0) {
            perror("fork");
            exit(EXIT_FAILURE);
        }
        if (childpid == 0) {
            close(server_fd);
            dup2(new_socket, 0);
            dup2(new_socket, 1);
            close(new_socket);
            execlp("cat", "cat", NULL);
            perror("execlp");
            exit(EXIT_FAILURE);
        }
        close(new_socket);
    }
    return 0;
}