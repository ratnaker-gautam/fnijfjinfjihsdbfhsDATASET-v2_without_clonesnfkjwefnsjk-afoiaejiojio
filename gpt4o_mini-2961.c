//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void smtp_send(int sockfd, const char *message) {
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("Failed to send message");
        exit(EXIT_FAILURE);
    }
}

void smtp_receive(int sockfd, char *buffer) {
    memset(buffer, 0, BUFFER_SIZE);
    if (recv(sockfd, buffer, BUFFER_SIZE - 1, 0) < 0) {
        perror("Failed to receive message");
        exit(EXIT_FAILURE);
    }
}

void smtp_connect(const char *smtp_server) {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(smtp_server);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to SMTP server failed");
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];

    // Receive server response
    smtp_receive(sockfd, buffer);
    printf("Server: %s", buffer);

    // Send HELO
    smtp_send(sockfd, "HELO localhost\r\n");
    smtp_receive(sockfd, buffer);
    printf("Server: %s", buffer);

    // Specify sender
    smtp_send(sockfd, "MAIL FROM:<sender@example.com>\r\n");
    smtp_receive(sockfd, buffer);
    printf("Server: %s", buffer);

    // Specify recipient
    smtp_send(sockfd, "RCPT TO:<recipient@example.com>\r\n");
    smtp_receive(sockfd, buffer);
    printf("Server: %s", buffer);

    // Begin data
    smtp_send(sockfd, "DATA\r\n");
    smtp_receive(sockfd, buffer);
    printf("Server: %s", buffer);

    // Send email data
    smtp_send(sockfd, "Subject: Test Email\r\n");
    smtp_send(sockfd, "This is a test email sent from a simple SMTP client in C.\r\n");
    smtp_send(sockfd, ".\r\n");  // End of data
    smtp_receive(sockfd, buffer);
    printf("Server: %s", buffer);

    // Close connection
    smtp_send(sockfd, "QUIT\r\n");
    smtp_receive(sockfd, buffer);
    printf("Server: %s", buffer);

    close(sockfd);
}

int main() {
    const char *smtp_server = "127.0.0.1"; // Change to your SMTP server
    smtp_connect(smtp_server);
    return 0;
}