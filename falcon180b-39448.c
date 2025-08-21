//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define SMTP_PORT 25
#define SMTP_SERVER "smtp.gmail.com"
#define EMAIL_FROM "your_email@gmail.com"
#define EMAIL_TO "recipient_email@gmail.com"
#define EMAIL_SUBJECT "Test Email"
#define EMAIL_BODY "This is a test email sent using a SMTP client program."

void send_email(int sockfd) {
    char buffer[BUFFER_SIZE];
    sprintf(buffer, "HELO %s\r\n", EMAIL_FROM);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    sprintf(buffer, "MAIL FROM: %s\r\n", EMAIL_FROM);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    sprintf(buffer, "RCPT TO: %s\r\n", EMAIL_TO);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    sprintf(buffer, "DATA\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    sprintf(buffer, "Subject: %s\r\n\r\n%s\r\n.\r\n", EMAIL_SUBJECT, EMAIL_BODY);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    close(sockfd);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        return 1;
    }
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SMTP_SERVER);
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server\n");
        return 1;
    }
    send_email(sockfd);
    return 0;
}