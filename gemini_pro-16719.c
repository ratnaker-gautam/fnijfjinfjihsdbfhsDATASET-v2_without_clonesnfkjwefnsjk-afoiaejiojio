//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>

int main() {
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket for TCP communication
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Initialize the server address structure
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(25);  // SMTP port
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect() failed");
        exit(EXIT_FAILURE);
    }

    // Send the HELO command to the server
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "HELO localhost\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send() failed");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv() failed");
        exit(EXIT_FAILURE);
    }

    // Send the MAIL FROM command to the server
    snprintf(buffer, sizeof(buffer), "MAIL FROM: <sender@example.com>\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send() failed");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv() failed");
        exit(EXIT_FAILURE);
    }

    // Send the RCPT TO command to the server
    snprintf(buffer, sizeof(buffer), "RCPT TO: <recipient@example.com>\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send() failed");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv() failed");
        exit(EXIT_FAILURE);
    }

    // Send the DATA command to the server
    snprintf(buffer, sizeof(buffer), "DATA\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send() failed");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv() failed");
        exit(EXIT_FAILURE);
    }

    // Send the email message to the server
    snprintf(
        buffer,
        sizeof(buffer),
        "From: sender@example.com\nTo: recipient@example.com\nSubject: Test Email\n\nThis is a test email message.\n"
    );
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send() failed");
        exit(EXIT_FAILURE);
    }

    // Send the dot (.) command to indicate the end of the message
    snprintf(buffer, sizeof(buffer), ".\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send() failed");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv() failed");
        exit(EXIT_FAILURE);
    }

    // Send the QUIT command to the server to close the connection
    snprintf(buffer, sizeof(buffer), "QUIT\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send() failed");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    close(sockfd);

    return 0;
}