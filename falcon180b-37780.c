//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define BUFF_SIZE 1024


int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, i;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFF_SIZE];
    struct timeval timeout;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    portno = atoi("8080");
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sockfd, 5);
    printf("Server is listening on port %d\n", portno);

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept failed");
            exit(1);
        }
        printf("Connection from %s\n", inet_ntoa(cli_addr.sin_addr));

        for (i = 0; i < 10; i++) {
            memset(buffer, 0, BUFF_SIZE);
            sprintf(buffer, "Message %d\n", i);
            send(newsockfd, buffer, strlen(buffer), 0);
            sleep(1);
        }

        close(newsockfd);
    }

    return 0;
}