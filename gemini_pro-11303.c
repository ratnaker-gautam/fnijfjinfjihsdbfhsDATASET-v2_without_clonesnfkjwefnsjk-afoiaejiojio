//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT 25

int main() {
    int sockfd, n;
    struct sockaddr_in servaddr;
    char buffer[1024];

    // Create a TCP socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(1);
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(1);
    }

    // Send the HELO command
    strcpy(buffer, "HELO localhost\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    if ((n = recv(sockfd, buffer, sizeof(buffer), 0)) < 0) {
        perror("recv");
        exit(1);
    }

    // Print the server's response
    printf("%s\n", buffer);

    // Send the MAIL FROM command
    strcpy(buffer, "MAIL FROM: sender@example.com\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    if ((n = recv(sockfd, buffer, sizeof(buffer), 0)) < 0) {
        perror("recv");
        exit(1);
    }

    // Print the server's response
    printf("%s\n", buffer);

    // Send the RCPT TO command
    strcpy(buffer, "RCPT TO: recipient@example.com\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    if ((n = recv(sockfd, buffer, sizeof(buffer), 0)) < 0) {
        perror("recv");
        exit(1);
    }

    // Print the server's response
    printf("%s\n", buffer);

    // Send the DATA command
    strcpy(buffer, "DATA\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    if ((n = recv(sockfd, buffer, sizeof(buffer), 0)) < 0) {
        perror("recv");
        exit(1);
    }

    // Print the server's response
    printf("%s\n", buffer);

    // Send the email message
    strcpy(buffer, "Subject: This is a test email\r\n\r\nThis is the body of the email.\r\n.\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    if ((n = recv(sockfd, buffer, sizeof(buffer), 0)) < 0) {
        perror("recv");
        exit(1);
    }

    // Print the server's response
    printf("%s\n", buffer);

    // Send the QUIT command
    strcpy(buffer, "QUIT\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Close the socket
    close(sockfd);

    return 0;
}