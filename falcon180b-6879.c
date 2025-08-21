//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>
#include <sys/time.h>

void main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in servaddr;
    char buffer[1024];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(110);

    if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
        printf("Invalid address\n");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        printf("Error connecting\n");
        exit(1);
    }

    printf("Connected to POP3 server\n");

    char username[100] = "user";
    char password[100] = "password";

    send(sockfd, username, strlen(username), 0);
    send(sockfd, "\r\n", 2, 0);

    send(sockfd, password, strlen(password), 0);
    send(sockfd, "\r\n", 2, 0);

    char command[100] = "STAT\r\n";
    send(sockfd, command, strlen(command), 0);

    while (1) {
        bzero(buffer, 1024);
        n = recv(sockfd, buffer, 1024, 0);
        if (n <= 0) {
            printf("Disconnected from server\n");
            exit(1);
        }
        printf("Received: %s", buffer);
    }
    close(sockfd);
}