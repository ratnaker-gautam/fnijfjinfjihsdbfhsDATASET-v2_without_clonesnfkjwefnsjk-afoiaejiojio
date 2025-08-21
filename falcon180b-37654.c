//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define PORT 21
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clientlen, n;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in serv_addr, cli_addr;
    FILE *fp;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    portno = PORT;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    listen(sockfd, 5);

    while (1) {
        clientlen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clientlen);

        if (newsockfd < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Connection with %s:%d established\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        switch(fork()) {
            case -1:
                perror("Fork failed");
                exit(EXIT_FAILURE);
            case 0:
                close(sockfd);
                dup2(newsockfd, 0);
                dup2(newsockfd, 1);
                dup2(newsockfd, 2);

                execlp("ls", "ls", NULL);

                perror("Exec failed");
                exit(EXIT_FAILURE);

            default:
                close(newsockfd);
        }
    }

    return 0;
}