//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 25
#define MAX_LINE_LEN 1024
#define SERVER_ADDRESS "smtp.example.com"

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[MAX_LINE_LEN];
    char message[MAX_LINE_LEN];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    inet_pton(AF_INET, SERVER_ADDRESS, &server_addr.sin_addr);
    server_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    strcpy(message, "HELO example.com\r\n");
    send(sockfd, message, strlen(message), 0);

    strcpy(message, "MAIL FROM: sender@example.com\r\n");
    send(sockfd, message, strlen(message), 0);

    strcpy(message, "RCPT TO: recipient@example.com\r\n");
    send(sockfd, message, strlen(message), 0);

    strcpy(message, "DATA\r\n");
    send(sockfd, message, strlen(message), 0);

    strcpy(message, "Subject: Test Message\r\n\r\n");
    send(sockfd, message, strlen(message), 0);

    strcpy(message, "This is a test message.\r\n.\r\n");
    send(sockfd, message, strlen(message), 0);

    strcpy(message, "QUIT\r\n");
    send(sockfd, message, strlen(message), 0);

    close(sockfd);

    return 0;
}