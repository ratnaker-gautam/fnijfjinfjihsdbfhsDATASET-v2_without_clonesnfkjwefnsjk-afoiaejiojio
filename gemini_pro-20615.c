//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAXLINE 1024

int main() {
    int sockfd;
    struct sockaddr_in servaddr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = INADDR_ANY;

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    char buffer[MAXLINE];
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        printf("Enter a message: ");
        fgets(buffer, MAXLINE, stdin);

        if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
            perror("send");
            exit(EXIT_FAILURE);
        }

        memset(buffer, 0, sizeof(buffer));
        if (recv(sockfd, buffer, MAXLINE, 0) == -1) {
            perror("recv");
            exit(EXIT_FAILURE);
        }

        printf("Received from server: %s", buffer);
    }

    close(sockfd);
    return 0;
}