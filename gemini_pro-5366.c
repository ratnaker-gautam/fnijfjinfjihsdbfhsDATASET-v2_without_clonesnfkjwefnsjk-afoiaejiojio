//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 25

int main() {
    int sockfd, n;
    struct sockaddr_in servaddr;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(1);
    }

    // Send a HELO command
    strcpy(buffer, "HELO mail.example.com\r\n");
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n < 0) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    n = recv(sockfd, buffer, 1024, 0);
    if (n < 0) {
        perror("recv");
        exit(1);
    }

    // Print the server's response
    printf("%s", buffer);

    // Send a MAIL FROM command
    strcpy(buffer, "MAIL FROM: <sender@example.com>\r\n");
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n < 0) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    n = recv(sockfd, buffer, 1024, 0);
    if (n < 0) {
        perror("recv");
        exit(1);
    }

    // Print the server's response
    printf("%s", buffer);

    // Send a RCPT TO command
    strcpy(buffer, "RCPT TO: <recipient@example.com>\r\n");
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n < 0) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    n = recv(sockfd, buffer, 1024, 0);
    if (n < 0) {
        perror("recv");
        exit(1);
    }

    // Print the server's response
    printf("%s", buffer);

    // Send a DATA command
    strcpy(buffer, "DATA\r\n");
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n < 0) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    n = recv(sockfd, buffer, 1024, 0);
    if (n < 0) {
        perror("recv");
        exit(1);
    }

    // Print the server's response
    printf("%s", buffer);

    // Send the email message
    strcpy(buffer, "Subject: Test email\r\n\r\nThis is a test email.\r\n.\r\n");
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n < 0) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    n = recv(sockfd, buffer, 1024, 0);
    if (n < 0) {
        perror("recv");
        exit(1);
    }

    // Print the server's response
    printf("%s", buffer);

    // Send a QUIT command
    strcpy(buffer, "QUIT\r\n");
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n < 0) {
        perror("send");
        exit(1);
    }

    // Close the socket
    close(sockfd);

    return 0;
}