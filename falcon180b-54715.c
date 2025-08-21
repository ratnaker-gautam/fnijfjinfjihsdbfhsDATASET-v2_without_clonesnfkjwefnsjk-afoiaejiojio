//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>

#define PORT 21
#define MAX_LINE 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_LINE];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to FTP server\n");

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        printf("Enter command: ");
        fgets(buffer, MAX_LINE, stdin);
        send(sockfd, buffer, strlen(buffer), 0);

        n = recv(sockfd, buffer, MAX_LINE, 0);
        if (n < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        } else if (n == 0) {
            printf("FTP server closed connection\n");
            break;
        }

        printf("FTP server response: %s", buffer);
    }

    close(sockfd);
    return 0;
}