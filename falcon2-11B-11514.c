//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: invasive
#include <stdio.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/wait.h>
#include <signal.h>

void setup_firewall(int *socket_fd) {
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_port = htons(80);
    address.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (bind(socket_fd, (struct sockaddr *)&address, sizeof(address)) == -1) {
        perror("bind failed");
        exit(1);
    }
    if (listen(socket_fd, 5) == -1) {
        perror("listen");
        exit(1);
    }
    printf("Firewall started on port 80\n");
}

int main() {
    int socket_fd, new_socket_fd, conn_fd, chld_pid, c;
    struct sockaddr_in address;
    struct hostent *server;
    char buffer[1024];
    setup_firewall(&socket_fd);
    while (1) {
        new_socket_fd = accept(socket_fd, (struct sockaddr *)&address, (socklen_t*)&chld_pid);
        if (new_socket_fd == -1) {
            perror("accept");
            continue;
        }
        printf("New connection: %s\n", inet_ntoa(address.sin_addr));
        conn_fd = dup(new_socket_fd);
        if (conn_fd == -1) {
            perror("dup");
            exit(1);
        }
        if (fork() == 0) {
            close(new_socket_fd);
            close(socket_fd);
            printf("Connection established: %s\n", inet_ntoa(address.sin_addr));
            fflush(stdout);
            signal(SIGPIPE, SIG_IGN);
            execve("/bin/bash", "/bin/bash", NULL);
            exit(0);
        }
        close(new_socket_fd);
        close(socket_fd);
        waitpid(chld_pid, &c, 0);
        printf("Connection closed: %s\n", inet_ntoa(address.sin_addr));
    }
    return 0;
}