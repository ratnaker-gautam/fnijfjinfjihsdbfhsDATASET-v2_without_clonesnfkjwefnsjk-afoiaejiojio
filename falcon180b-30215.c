//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 21
#define MAX_LINE 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr;
    struct sockaddr_in cli_addr;
    char buffer[MAX_LINE];
    int n;
    char *token;
    char *username = "anonymous";
    char *password = "anonymous@example.com";
    char *command = "USER anonymous\r\n";
    char *data = "PASS anonymous@example.com\r\n";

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

    printf("Connected to server\n");

    send(sockfd, command, strlen(command), 0);
    send(sockfd, data, strlen(data), 0);

    while (1) {
        bzero(buffer, MAX_LINE);
        n = read(sockfd, buffer, MAX_LINE);
        if (n < 0) {
            perror("read failed");
            exit(EXIT_FAILURE);
        }

        printf("Received: %s", buffer);

        token = strtok(buffer, "\r\n");
        while (token!= NULL) {
            if (strcmp(token, "220") == 0) {
                printf("Server ready\n");
            } else if (strcmp(token, "331") == 0) {
                printf("Password required\n");
            } else if (strcmp(token, "230") == 0) {
                printf("Login successful\n");
            }

            token = strtok(NULL, "\r\n");
        }
    }

    close(sockfd);
    return 0;
}