//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024
#define SERVER_ADDRESS "127.0.0.1"
#define SERVER_PORT 25

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    time_t current_time;
    struct tm *time_info;
    char *timestamp;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_ADDRESS, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    time(&current_time);
    time_info = localtime(&current_time);
    timestamp = asctime(time_info);

    send(sockfd, "EHLO client\r\n", strlen("EHLO client\r\n"), 0);
    send(sockfd, "MAIL FROM:<sender@example.com>\r\n", strlen("MAIL FROM:<sender@example.com>\r\n"), 0);
    send(sockfd, "RCPT TO:<recipient@example.com>\r\n", strlen("RCPT TO:<recipient@example.com>\r\n"), 0);
    send(sockfd, "DATA\r\n", strlen("DATA\r\n"), 0);
    send(sockfd, "Subject: Test message\r\n", strlen("Subject: Test message\r\n"), 0);
    send(sockfd, "\r\n", strlen("\r\n"), 0);
    send(sockfd, "Test message body.\r\n", strlen("Test message body.\r\n"), 0);
    send(sockfd, ".\r\n", strlen(".\r\n"), 0);

    close(sockfd);

    return 0;
}