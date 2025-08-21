//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Introspection: Reflecting on the program's own structure
    printf("I am a SMTP client program.\n");
    printf("My purpose is to send emails.\n");
    printf("I will connect to an SMTP server and follow the SMTP protocol.\n");

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Connect to the SMTP server
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(25);
    if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Read the welcome message
    char buf[1024];
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("Welcome message: %s\n", buf);

    // Send the HELO command
    sprintf(buf, "HELO localhost\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response to the HELO command
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("Response to the HELO command: %s\n", buf);

    // Send the MAIL FROM command
    sprintf(buf, "MAIL FROM: <sender@localhost>\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response to the MAIL FROM command
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("Response to the MAIL FROM command: %s\n", buf);

    // Send the RCPT TO command
    sprintf(buf, "RCPT TO: <recipient@localhost>\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response to the RCPT TO command
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("Response to the RCPT TO command: %s\n", buf);

    // Send the DATA command
    sprintf(buf, "DATA\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response to the DATA command
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("Response to the DATA command: %s\n", buf);

    // Send the email message
    sprintf(buf, "Subject: Test email\r\n\r\nThis is a test email.\r\n.\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response to the email message
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("Response to the email message: %s\n", buf);

    // Send the QUIT command
    sprintf(buf, "QUIT\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response to the QUIT command
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("Response to the QUIT command: %s\n", buf);

    // Close the socket
    close(sockfd);

    return 0;
}