//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT 25
#define SMTP_HOST "smtp.example.com"
#define SMTP_USER "username@example.com"
#define SMTP_PASS "password"
#define SMTP_RECIPIENT "recipient@example.com"
#define SMTP_SUBJECT "Test email"
#define SMTP_BODY "This is a test email.\n"

int main(int argc, char **argv) {
    int sockfd;
    struct sockaddr_in servaddr;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, SMTP_HOST, &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        return 1;
    }

    // Receive the server's greeting
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the EHLO command
    sprintf(buffer, "EHLO %s\r\n", SMTP_HOST);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the server's response
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the AUTH LOGIN command
    sprintf(buffer, "AUTH LOGIN\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the server's response
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the username
    sprintf(buffer, "%s\r\n", SMTP_USER);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the server's response
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the password
    sprintf(buffer, "%s\r\n", SMTP_PASS);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the server's response
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the MAIL FROM command
    sprintf(buffer, "MAIL FROM: <%s>\r\n", SMTP_USER);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the server's response
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the RCPT TO command
    sprintf(buffer, "RCPT TO: <%s>\r\n", SMTP_RECIPIENT);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the server's response
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the DATA command
    sprintf(buffer, "DATA\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the server's response
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the email header
    sprintf(buffer, "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n", SMTP_USER, SMTP_RECIPIENT, SMTP_SUBJECT);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send the email body
    if (send(sockfd, SMTP_BODY, strlen(SMTP_BODY), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send the dot (.) to end the email
    sprintf(buffer, ".\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the server's response
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the QUIT command
    sprintf(buffer, "QUIT\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // Close the socket
    close(sockfd);

    return 0;
}