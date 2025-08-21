//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <errno.h>
#include <ctype.h>

#define BUF_SIZE 1024
#define PORT 21

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, ret;
    char buffer[BUF_SIZE];
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    pid_t childpid;
    char *cmd;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind
    ret = bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (ret < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen
    ret = listen(sockfd, 5);
    if (ret < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        childpid = fork();
        if (childpid == 0) {
            // Child process
            close(sockfd);

            dup2(newsockfd, 0);
            dup2(newsockfd, 1);
            dup2(newsockfd, 2);

            close(newsockfd);

            execlp("ftp", "ftp", NULL);
            perror("execlp");
            exit(EXIT_FAILURE);
        } else {
            // Parent process
            close(newsockfd);
        }
    }

    return 0;
}