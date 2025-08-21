//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>

#define MAXLINE 256

int main()
{
    int sockfd, n;
    struct sockaddr_in servaddr;
    char buffer[MAXLINE];
    char hostname[MAXLINE];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(80);
    servaddr.sin_addr.s_addr = inet_addr("www.google.com");

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    if (gethostname(hostname, sizeof(hostname)) == -1) {
        perror("gethostname failed");
        exit(EXIT_FAILURE);
    }

    printf("My hostname is: %s\n", hostname);

    if ((n = read(sockfd, buffer, MAXLINE)) < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }

    printf("Received data: %s\n", buffer);

    close(sockfd);

    return 0;
}