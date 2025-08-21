//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: inquisitive
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <time.h>
#include <signal.h>
#include <pthread.h>

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];
    int n;
    int length;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Failed to create socket\n");
        return -1;
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = 12345;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        printf("Failed to bind\n");
        return -1;
    }

    listen(sockfd, 5);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &length);
        if (newsockfd < 0) {
            printf("Failed to accept\n");
            return -1;
        }

        printf("Connected to %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1) {
            n = read(newsockfd, buffer, sizeof(buffer));
            if (n < 0) {
                printf("Failed to read from client\n");
                return -1;
            } else if (n == 0) {
                printf("Client disconnected\n");
                close(newsockfd);
                break;
            } else {
                write(newsockfd, buffer, n);
            }
        }

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}