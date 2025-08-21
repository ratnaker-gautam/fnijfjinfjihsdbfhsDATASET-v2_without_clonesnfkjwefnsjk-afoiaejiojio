//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CONN 10
#define MAX_BUF 1024

int main() {
    int sockfd, newsockfd, portno, n;
    char buffer[MAX_BUF];
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = 5000;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, MAX_CONN);

    clilen = sizeof(cli_addr);
    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        pid_t childpid = fork();
        if (childpid == 0) {
            close(sockfd);
            while (1) {
                bzero(buffer, MAX_BUF);
                n = read(newsockfd, buffer, MAX_BUF - 1);
                if (n < 0) {
                    perror("ERROR reading from socket");
                    exit(1);
                }

                if (strstr(buffer, "HACK") != NULL) {
                    char *ip = inet_ntoa(cli_addr.sin_addr);
                    printf("Intrusion detected from IP address: %s\n", ip);
                    close(newsockfd);
                    exit(0);
                }

                n = write(newsockfd, buffer, strlen(buffer));
                if (n < 0) {
                    perror("ERROR writing to socket");
                    exit(1);
                }
            }
            close(newsockfd);
            exit(0);
        } else {
            close(newsockfd);
        }
    }

    close(sockfd);
    return 0;
}