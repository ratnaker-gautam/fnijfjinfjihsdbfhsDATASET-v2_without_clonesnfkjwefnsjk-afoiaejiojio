//MISTRAL-7B DATASET v1.0 Category: Building a SMTP Client ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define SERVER_PORT 25
#define BUFFER_SIZE 1024

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        die("Invalid address/ Address not supported");
    }

    if ((sockfd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)) < 0) {
        die("Socket creation failed");
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        die("Connection failed");
    }

    printf("Connected to SMTP server\n");

    // EHLO command
    write(sockfd, "HELO localhost\r\n", strlen("HELO localhost\r\n"));

    // Response handling
    ssize_t n = read(sockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
        die("Error reading from server");
    }
    printf("Response: %s\n", buffer);

    // Mail From: command
    write(sockfd, "MAIL FROM:<sender@example.com>\r\n", strlen("MAIL FROM:<sender@example.com>\r\n"));

    // Response handling
    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
        die("Error reading from server");
    }
    printf("Response: %s\n", buffer);

    // Rcpt To: command
    write(sockfd, "RCPT TO:<recipient@example.com>\r\n", strlen("RCPT TO:<recipient@example.com>\r\n"));

    // Response handling
    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
        die("Error reading from server");
    }
    printf("Response: %s\n", buffer);

    // Data command
    write(sockfd, "DATA\r\n", strlen("DATA\r\n"));

    // Response handling
    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
        die("Error reading from server");
    }
    printf("Response: %s\n", buffer);

    // Message content
    const char *message = "Subject: Test Message\r\n\r\nThis is a test message.";

    // Send message content
    write(sockfd, message, strlen(message));

    // Quit command
    write(sockfd, "QUIT\r\n", strlen("QUIT\r\n"));

    // Response handling
    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
        die("Error reading from server");
    }
    printf("Response: %s\n", buffer);

    close(sockfd);

    return 0;
}