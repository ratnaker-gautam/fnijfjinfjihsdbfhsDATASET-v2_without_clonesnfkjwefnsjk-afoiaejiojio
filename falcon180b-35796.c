//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 25
#define MAX_LINE 1024
#define SMTP_SERVER "smtp.gmail.com"

int main() {

    int sockfd;
    struct sockaddr_in serveraddr;
    int addrlen;

    char *message = "From: sender@example.com\r\n"
                    "To: recipient@example.com\r\n"
                    "Subject: SMTP Test\r\n"
                    "\r\n"
                    "This is a test message sent using SMTP.\r\n";

    char hostname[32];
    strcpy(hostname, SMTP_SERVER);

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    serveraddr.sin_addr.s_addr = inet_addr(hostname);

    addrlen = sizeof(serveraddr);

    if (connect(sockfd, (struct sockaddr *)&serveraddr, addrlen) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to SMTP server\n");

    char *helo = "HELO localhost\r\n";
    send(sockfd, helo, strlen(helo), 0);

    char *mail_from = "MAIL FROM:<sender@example.com>\r\n";
    send(sockfd, mail_from, strlen(mail_from), 0);

    char *rcpt_to = "RCPT TO:<recipient@example.com>\r\n";
    send(sockfd, rcpt_to, strlen(rcpt_to), 0);

    char *data = "DATA\r\n";
    send(sockfd, data, strlen(data), 0);

    char *dot = ".\r\n";
    send(sockfd, dot, strlen(dot), 0);

    send(sockfd, message, strlen(message), 0);

    char *quit = "QUIT\r\n";
    send(sockfd, quit, strlen(quit), 0);

    close(sockfd);

    printf("Message sent successfully\n");

    return 0;
}