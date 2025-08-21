//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 25
#define MAX_DATA_SIZE 1024
#define MAX_COMMAND_SIZE 512

int main() {
    int sockfd, retval;
    struct sockaddr_in serveraddr;
    char recvbuffer[MAX_DATA_SIZE];
    char sendbuffer[MAX_DATA_SIZE];
    char commandbuffer[MAX_COMMAND_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serveraddr.sin_addr);

    retval = connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr));
    if (retval == -1) {
        perror("connect");
        exit(1);
    }

    printf("Connected to server\n");

    sprintf(commandbuffer, "HELO test.com\r\n");
    send(sockfd, commandbuffer, strlen(commandbuffer), 0);

    sprintf(commandbuffer, "MAIL FROM: test@test.com\r\n");
    send(sockfd, commandbuffer, strlen(commandbuffer), 0);

    sprintf(commandbuffer, "RCPT TO: recipient@example.com\r\n");
    send(sockfd, commandbuffer, strlen(commandbuffer), 0);

    sprintf(commandbuffer, "DATA\r\n");
    send(sockfd, commandbuffer, strlen(commandbuffer), 0);

    sprintf(commandbuffer, "Subject: Test\r\n");
    send(sockfd, commandbuffer, strlen(commandbuffer), 0);

    sprintf(commandbuffer, "Test message\r\n.\r\n");
    send(sockfd, commandbuffer, strlen(commandbuffer), 0);

    close(sockfd);

    return 0;
}