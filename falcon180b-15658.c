//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int n;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);
    inet_pton(AF_INET, "localhost", &server_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Send HELO command
    send(sockfd, "HELO localhost\r\n", strlen("HELO localhost\r\n"), 0);

    // Send MAIL FROM command
    send(sockfd, "MAIL FROM: <sender@example.com>\r\n", strlen("MAIL FROM: <sender@example.com>\r\n"), 0);

    // Send RCPT TO command
    send(sockfd, "RCPT TO: <recipient@example.com>\r\n", strlen("RCPT TO: <recipient@example.com>\r\n"), 0);

    // Send DATA command
    send(sockfd, "DATA\r\n", strlen("DATA\r\n"), 0);

    // Send message body
    send(sockfd, "Subject: Test Message\r\n\r\nThis is a test message.\r\n.\r\n", strlen("Subject: Test Message\r\n\r\nThis is a test message.\r\n.\r\n"), 0);

    // Receive server response
    n = recv(sockfd, buffer, BUFFER_SIZE, 0);
    while (n > 0) {
        printf("Received: %s", buffer);
        n = recv(sockfd, buffer, BUFFER_SIZE, 0);
    }

    // Close socket
    close(sockfd);

    return 0;
}