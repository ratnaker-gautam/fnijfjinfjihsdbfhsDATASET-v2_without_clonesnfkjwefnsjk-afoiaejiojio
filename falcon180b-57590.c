//Falcon-180B DATASET v1.0 Category: Networking ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <sys/stat.h>

#define MAX_CLIENTS 10
#define PORT 8080
#define BACKLOG 5
#define BUFFER_SIZE 1024
#define ECHO_PORT 8081

int main() {
    int listen_fd, client_fd, echo_fd;
    struct sockaddr_in server_addr, client_addr, echo_addr;
    char buffer[BUFFER_SIZE];
    int addrlen;
    int opt = 1;
    int echo_pid;

    if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_fd, BACKLOG) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        addrlen = sizeof(client_addr);
        if ((client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addrlen)) == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("New connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        if ((echo_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
            perror("socket");
            exit(EXIT_FAILURE);
        }

        echo_addr.sin_family = AF_INET;
        echo_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        echo_addr.sin_port = htons(ECHO_PORT);

        if (connect(echo_fd, (struct sockaddr *)&echo_addr, sizeof(echo_addr)) == -1) {
            perror("connect");
            exit(EXIT_FAILURE);
        }

        if ((echo_pid = fork()) == -1) {
            perror("fork");
            exit(EXIT_FAILURE);
        } else if (echo_pid == 0) {
            close(listen_fd);
            close(client_fd);

            dup2(client_fd, 0);
            dup2(client_fd, 1);
            dup2(echo_fd, 2);

            close(client_fd);
            close(echo_fd);

            execlp("bash", "bash", NULL);

            perror("execlp");
            exit(EXIT_FAILURE);
        } else {
            close(echo_fd);
            close(client_fd);
        }
    }

    return 0;
}