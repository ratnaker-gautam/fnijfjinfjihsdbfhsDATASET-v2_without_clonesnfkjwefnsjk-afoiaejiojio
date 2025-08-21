//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>

#define SERVER_PORT 25
#define BUFFER_SIZE 1024
#define EMAIL_FROM "your_email@example.com"
#define EMAIL_TO "recipient_email@example.com"
#define EMAIL_SUBJECT "Test Email"
#define EMAIL_BODY "This is a test email sent from a C program."

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char *email_body = EMAIL_BODY;
    char *email_subject = EMAIL_SUBJECT;
    char *email_from = EMAIL_FROM;
    char *email_to = EMAIL_TO;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    bzero(&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    send(sockfd, "EHLO your_hostname\r\n", strlen("EHLO your_hostname\r\n"), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server response: %s\n", buffer);

    send(sockfd, "MAIL FROM: <your_email@example.com>\r\n", strlen("MAIL FROM: <your_email@example.com>\r\n"), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server response: %s\n", buffer);

    send(sockfd, "RCPT TO: <recipient_email@example.com>\r\n", strlen("RCPT TO: <recipient_email@example.com>\r\n"), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server response: %s\n", buffer);

    send(sockfd, "DATA\r\n", strlen("DATA\r\n"), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server response: %s\n", buffer);

    send(sockfd, "Subject: ", strlen("Subject: "), 0);
    send(sockfd, email_subject, strlen(email_subject), 0);
    send(sockfd, "\r\n", strlen("\r\n"), 0);
    send(sockfd, email_body, strlen(email_body), 0);
    send(sockfd, "\r\n.\r\n", strlen("\r\n.\r\n"), 0);

    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server response: %s\n", buffer);

    close(sockfd);

    return 0;
}