//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 25

int main() {
    int sockfd, n;
    char buffer[1024];
    struct sockaddr_in servaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Send a HELO command
    strcpy(buffer, "HELO client\r\n");
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive a response from the server
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buffer);

    // Send a MAIL FROM command
    strcpy(buffer, "MAIL FROM: <sender@example.com>\r\n");
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive a response from the server
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buffer);

    // Send a RCPT TO command
    strcpy(buffer, "RCPT TO: <recipient@example.com>\r\n");
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive a response from the server
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buffer);

    // Send a DATA command
    strcpy(buffer, "DATA\r\n");
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive a response from the server
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buffer);

    // Send the email body
    strcpy(buffer, "Subject: Test email\r\n\r\nThis is a test email.\r\n.\r\n");
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive a response from the server
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", buffer);

    // Close the connection
    close(sockfd);

    return 0;
}