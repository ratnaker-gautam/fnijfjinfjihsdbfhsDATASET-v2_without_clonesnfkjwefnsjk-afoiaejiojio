//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 25

int main()
{
    int sockfd, n;
    struct sockaddr_in servaddr;
    char buf[256];
    char *host = "smtp.example.com";

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, host, &servaddr.sin_addr) <= 0) {
        perror("inet_pton failed");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Enter your email address: ");
    fgets(buf, sizeof(buf), stdin);

    if (send(sockfd, buf, strlen(buf), 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    printf("SMTP server response: %s\n", buf);

    close(sockfd);
    return 0;
}