//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int server_fd, client_fd, pid, valread;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int port = 12345;
    char buffer[1000];

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(server_fd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t*)&valread)) == -1) {
            perror("accept");
            exit(1);
        }

        printf("New connection established\n");

        if (fork() == 0) {
            close(server_fd);
            close(client_fd);
            dup2(client_fd, STDIN_FILENO);
            dup2(client_fd, STDOUT_FILENO);
            dup2(client_fd, STDERR_FILENO);

            execvp("./client", NULL);
            perror("execvp");
        } else {
            close(client_fd);
        }
    }

    return 0;
}