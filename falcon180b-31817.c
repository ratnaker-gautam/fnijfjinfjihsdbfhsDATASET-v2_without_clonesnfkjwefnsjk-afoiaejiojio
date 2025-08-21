//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUF_SIZE 1024

void main() {
    int sockfd, n;
    struct sockaddr_in server;
    char buffer[BUF_SIZE];
    FILE *fp;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error opening socket\n");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(21);
    inet_pton(AF_INET, "localhost", &server.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        printf("Enter command: ");
        fgets(buffer, BUF_SIZE, stdin);
        if (strcmp(buffer, "quit\n") == 0) {
            break;
        }
        n = send(sockfd, buffer, strlen(buffer), 0);
        if (n == -1) {
            printf("Error sending data\n");
            exit(1);
        }
        memset(buffer, 0, BUF_SIZE);
        n = recv(sockfd, buffer, BUF_SIZE, 0);
        if (n == -1) {
            printf("Error receiving data\n");
            exit(1);
        }
        printf("%s", buffer);
    }

    close(sockfd);
    exit(0);
}