//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFLEN 1024
#define PORT 8080
#define SERVER "127.0.0.1"

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFLEN];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER);
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        printf("Enter your message: ");
        fgets(buffer, BUFLEN, stdin);
        send(sockfd, buffer, strlen(buffer), 0);
        bzero(buffer, BUFLEN);
        n = recv(sockfd, buffer, BUFLEN, 0);
        if (n < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }
        printf("Received message: %s", buffer);
    }

    close(sockfd);
    return 0;
}