//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
    int sockfd;
    struct sockaddr_in servaddr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(25);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    char buffer[1024];
    int n;

    while (1) {
        printf("Enter command: ");
        fgets(buffer, sizeof(buffer), stdin);

        if (strcmp(buffer, "quit\n") == 0) {
            break;
        }

        n = write(sockfd, buffer, strlen(buffer));
        if (n < 0) {
            perror("write failed");
            exit(EXIT_FAILURE);
        }

        n = read(sockfd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("read failed");
            exit(EXIT_FAILURE);
        }

        printf("%s", buffer);
    }

    close(sockfd);
    return 0;
}