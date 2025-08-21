//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define PORT 25
#define MAX_DATA 1024

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, clientlen, n;
    struct sockaddr_in serveraddr, clientaddr;
    char buffer[MAX_DATA];

    if (argc < 3) {
        printf("Usage:./client <IP Address> <Port Number>\n");
        exit(0);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error: Unable to create socket.\n");
        exit(0);
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    inet_pton(AF_INET, argv[1], &serveraddr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        printf("Error: Unable to connect to server.\n");
        exit(0);
    }

    printf("Connected to server.\n");

    while (1) {
        memset(buffer, '\0', MAX_DATA);
        printf("Enter message: ");
        fgets(buffer, MAX_DATA, stdin);

        if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
            printf("Error: Unable to send message.\n");
            exit(0);
        }

        memset(buffer, '\0', MAX_DATA);
        n = recv(sockfd, buffer, MAX_DATA, 0);

        if (n < 0) {
            printf("Error: Unable to receive message.\n");
            exit(0);
        }

        printf("Received message: %s\n", buffer);
    }

    close(sockfd);

    return 0;
}

void error_handling(char *message) {
    printf("Error: %s\n", message);
    exit(0);
}