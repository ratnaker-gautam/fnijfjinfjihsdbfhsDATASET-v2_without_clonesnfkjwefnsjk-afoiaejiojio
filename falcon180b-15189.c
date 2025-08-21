//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define PORT 21
#define MAX 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, len;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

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
        printf("Enter command: ");
        fgets(buffer, MAX, stdin);
        send(sockfd, buffer, strlen(buffer), 0);

        memset(buffer, '\0', MAX);
        len = recv(sockfd, buffer, MAX, 0);
        printf("Received response: %s\n", buffer);

        if (strncmp(buffer, "220", 3) == 0) {
            printf("Connected to FTP server\n");
        } else if (strncmp(buffer, "530", 3) == 0) {
            printf("Incorrect login\n");
        } else if (strncmp(buffer, "550", 3) == 0) {
            printf("File not found\n");
        } else if (strncmp(buffer, "226", 3) == 0) {
            break;
        }
    }

    close(sockfd);
    return 0;
}