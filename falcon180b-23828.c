//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define PORT 25
#define BUF_SIZE 1024

int main() {
    int sockfd, ret;
    struct sockaddr_in server_addr;
    char buffer[BUF_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error: Failed to create socket.\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    ret = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret == -1) {
        printf("Error: Failed to connect to server.\n");
        exit(1);
    }

    printf("Connected to SMTP server.\n");

    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char date[32];
    strftime(date, sizeof(date), "%a, %d %b %Y %H:%M:%S", tm);

    snprintf(buffer, BUF_SIZE, "HELO alan.turing\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    snprintf(buffer, BUF_SIZE, "MAIL FROM:<%s@example.com>\r\n", "example");
    send(sockfd, buffer, strlen(buffer), 0);

    snprintf(buffer, BUF_SIZE, "RCPT TO:<%s@example.com>\r\n", "example");
    send(sockfd, buffer, strlen(buffer), 0);

    snprintf(buffer, BUF_SIZE, "DATA\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    snprintf(buffer, BUF_SIZE, "Subject: Test Email - %s\r\n", date);
    send(sockfd, buffer, strlen(buffer), 0);

    snprintf(buffer, BUF_SIZE, "Test email sent from SMTP client.\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    snprintf(buffer, BUF_SIZE, ".\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    close(sockfd);

    printf("Email sent successfully.\n");

    return 0;
}