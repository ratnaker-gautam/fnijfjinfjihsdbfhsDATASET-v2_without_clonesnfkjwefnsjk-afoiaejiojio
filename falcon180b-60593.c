//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define PORT 25
#define BUFFER_SIZE 1024
#define EMAIL_FROM "sender@example.com"
#define EMAIL_TO "recipient@example.com"
#define EMAIL_SUBJECT "Test Email"
#define EMAIL_BODY "This is a test email sent from a SMTP client program."

int main() {
    int sockfd;
    struct sockaddr_in serveraddr;
    char message[BUFFER_SIZE];
    char *ptr;
    int n;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    printf("Socket created\n");

    // Connect to server
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    serveraddr.sin_addr.s_addr = inet_addr("smtp.example.com");

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    // Send HELO command
    sprintf(message, "HELO %s\r\n", EMAIL_FROM);
    send(sockfd, message, strlen(message), 0);

    // Send MAIL FROM command
    sprintf(message, "MAIL FROM:<%s>\r\n", EMAIL_FROM);
    send(sockfd, message, strlen(message), 0);

    // Send RCPT TO command
    sprintf(message, "RCPT TO:<%s>\r\n", EMAIL_TO);
    send(sockfd, message, strlen(message), 0);

    // Send DATA command
    sprintf(message, "DATA\r\n");
    send(sockfd, message, strlen(message), 0);

    // Send email body
    sprintf(message, "Subject: %s\r\n\r\n%s\r\n.\r\n", EMAIL_SUBJECT, EMAIL_BODY);
    send(sockfd, message, strlen(message), 0);

    // Close connection
    close(sockfd);

    printf("Email sent successfully\n");

    return 0;
}