//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(25);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    portno = htons(serv_addr.sin_port);

    printf("Waiting for connection...\n");
    while (1) {
        sockfd = accept(sockfd, (struct sockaddr *) &serv_addr, (socklen_t *) &n);
        if (sockfd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection from %s\n", inet_ntoa(serv_addr.sin_addr));

        memset(buffer, 0, sizeof(buffer));
        n = read(sockfd, buffer, sizeof(buffer));

        if (n < 0) {
            perror("read");
            close(sockfd);
            continue;
        }

        printf("Message: %s\n", buffer);
        n = write(sockfd, "250 OK\r\n", strlen("250 OK\r\n"));

        if (n < 0) {
            perror("write");
            close(sockfd);
            continue;
        }

        close(sockfd);
        break;
    }

    return 0;
}