//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define POP3_PORT 110
#define USERNAME "username"
#define PASSWORD "password"
#define SERVER_ADDRESS "pop3.example.com"

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in serveraddr;
    char *command = "USER ";
    char *username = USERNAME;
    char *password = PASSWORD;
    char buffer[BUFFER_SIZE];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(POP3_PORT);
    serveraddr.sin_addr.s_addr = inet_addr(SERVER_ADDRESS);

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to %s:%d\n", SERVER_ADDRESS, POP3_PORT);

    send(sockfd, command, strlen(command), 0);
    send(sockfd, username, strlen(username), 0);
    send(sockfd, password, strlen(password), 0);

    while (1) {
        memset(buffer, '\0', BUFFER_SIZE);
        if ((n = recv(sockfd, buffer, BUFFER_SIZE, 0)) <= 0) {
            if (n == 0) {
                printf("Connection closed by server\n");
            } else {
                perror("recv failed");
            }
            break;
        }
        printf("Received: %s", buffer);
    }

    close(sockfd);
    return 0;
}