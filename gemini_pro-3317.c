//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>

// SMTP port (default)
#define SMTP_PORT 25

// SMTP commands
#define HELO    "HELO mydomain.com\r\n"
#define MAIL_FROM  "MAIL FROM: <sender@mydomain.com>\r\n"
#define RCPT_TO    "RCPT TO: <recipient@theirdomain.com>\r\n"
#define DATA    "DATA\r\n"
#define DATA_END  "\r\n.\r\n"
#define QUIT    "QUIT\r\n"

int main(int argc, char *argv[])
{
    // Validate arguments
    if (argc < 4) {
        printf("Usage: %s <SMTP server> <sender email> <recipient email>\n", argv[0]);
        exit(1);
    }

    // Extract arguments
    char *server = argv[1];
    char *sender = argv[2];
    char *recipient = argv[3];

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket() failed");
        exit(1);
    }

    // Connect to the SMTP server
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, server, &addr.sin_addr) != 1) {
        perror("inet_pton() failed");
        exit(1);
    }
    if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect() failed");
        exit(1);
    }

    // SMTP handshake
    char buffer[256];

    // Receive server greeting
    if (recv(sockfd, buffer, sizeof(buffer), 0) <= 0) {
        perror("recv() failed");
        exit(1);
    }
    printf("Server greeting: %s", buffer);

    // Send HELO command
    if (send(sockfd, HELO, strlen(HELO), 0) == -1) {
        perror("send() failed");
        exit(1);
    }

    // Receive server response
    if (recv(sockfd, buffer, sizeof(buffer), 0) <= 0) {
        perror("recv() failed");
        exit(1);
    }
    printf("Server response to HELO: %s", buffer);

    // Send MAIL FROM command
    if (send(sockfd, MAIL_FROM, strlen(MAIL_FROM), 0) == -1) {
        perror("send() failed");
        exit(1);
    }

    // Receive server response
    if (recv(sockfd, buffer, sizeof(buffer), 0) <= 0) {
        perror("recv() failed");
        exit(1);
    }
    printf("Server response to MAIL FROM: %s", buffer);

    // Send RCPT TO command
    if (send(sockfd, RCPT_TO, strlen(RCPT_TO), 0) == -1) {
        perror("send() failed");
        exit(1);
    }

    // Receive server response
    if (recv(sockfd, buffer, sizeof(buffer), 0) <= 0) {
        perror("recv() failed");
        exit(1);
    }
    printf("Server response to RCPT TO: %s", buffer);

    // Send DATA command
    if (send(sockfd, DATA, strlen(DATA), 0) == -1) {
        perror("send() failed");
        exit(1);
    }

    // Receive server response
    if (recv(sockfd, buffer, sizeof(buffer), 0) <= 0) {
        perror("recv() failed");
        exit(1);
    }
    printf("Server response to DATA: %s", buffer);

    // Send email message
    char message[1024];
    sprintf(message, "From: %s\nTo: %s\nSubject: Test Email\n\nThis is a test email.\n", sender, recipient);
    if (send(sockfd, message, strlen(message), 0) == -1) {
        perror("send() failed");
        exit(1);
    }

    // Send DATA END command
    if (send(sockfd, DATA_END, strlen(DATA_END), 0) == -1) {
        perror("send() failed");
        exit(1);
    }

    // Receive server response
    if (recv(sockfd, buffer, sizeof(buffer), 0) <= 0) {
        perror("recv() failed");
        exit(1);
    }
    printf("Server response to DATA END: %s", buffer);

    // Send QUIT command
    if (send(sockfd, QUIT, strlen(QUIT), 0) == -1) {
        perror("send() failed");
        exit(1);
    }

    // Close the socket
    close(sockfd);

    return 0;
}