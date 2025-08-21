//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 1024

void send_email(int sockfd, char *from, char *to, char *subject, char *body) {
    char buffer[BUFFER_SIZE];
    sprintf(buffer, "HELO localhost\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    sprintf(buffer, "MAIL FROM:<%s>\r\n", from);
    send(sockfd, buffer, strlen(buffer), 0);
    sprintf(buffer, "RCPT TO:<%s>\r\n", to);
    send(sockfd, buffer, strlen(buffer), 0);
    sprintf(buffer, "DATA\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    sprintf(buffer, "Subject: %s\r\n", subject);
    send(sockfd, buffer, strlen(buffer), 0);
    sprintf(buffer, "\r\n%s", body);
    send(sockfd, buffer, strlen(buffer), 0);
    sprintf(buffer, ".\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
}

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char *from = "you@localhost";
    char *to = "recipient@example.com";
    char *subject = "Test Email";
    char *body = "This is a test email sent from a SMTP client.";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);
    inet_pton(AF_INET, "localhost", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    send_email(sockfd, from, to, subject, body);

    close(sockfd);
    return 0;
}