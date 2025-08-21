//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    int n;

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
    puts("Server is listening");

    while (1) {
        cli_addr.sin_family = AF_INET;
        cli_addr.sin_addr.s_addr = INADDR_ANY;
        cli_addr.sin_port = 0;
        socklen_t clilen = sizeof(cli_addr);

        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept failed");
            exit(1);
        }

        puts("Connection accepted");

        while (1) {
            bzero(buffer, 1024);
            n = read(newsockfd, buffer, 1024);
            if (n < 0) {
                perror("read failed");
                exit(1);
            }
            buffer[n] = '\0';
            printf("Received message: %s\n", buffer);

            if (strcmp(buffer, "bye") == 0) {
                break;
            }

            bzero(buffer, 1024);
            strcat(buffer, "ACK: ");
            strcat(buffer, buffer);
            n = write(newsockfd, buffer, strlen(buffer));
            if (n < 0) {
                perror("write failed");
                exit(1);
            }
        }

        close(newsockfd);
    }

    return 0;
}