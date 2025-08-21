//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

void error_handling(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *cmd) {
    send(sockfd, cmd, strlen(cmd), 0);
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    printf("%s", buffer);
}

void send_email(int sockfd, const char *from, const char *to, const char *subject, const char *body) {
    char command[BUFFER_SIZE];

    // Send MAIL FROM
    snprintf(command, sizeof(command), "MAIL FROM:<%s>\r\n", from);
    send_command(sockfd, command);

    // Send RCPT TO
    snprintf(command, sizeof(command), "RCPT TO:<%s>\r\n", to);
    send_command(sockfd, command);

    // Start DATA
    send_command(sockfd, "DATA\r\n");

    // Send Subject and Body
    snprintf(command, sizeof(command), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send(sockfd, command, strlen(command), 0);

    // Receive response
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    printf("%s", buffer);
}

int main() {
    const char *smtp_server = "smtp.example.com"; // Replace with your SMTP server
    const char *username = "your_email@example.com"; // Replace with your email
    const char *password = "your_password"; // Replace with your password
    const char *from = "your_email@example.com"; // Your email
    const char *to = "recipient@example.com"; // Recipient's email
    const char *subject = "Test Email from C SMTP Client";
    const char *body = "Hello, this is a test email sent from a simple SMTP client written in C!";

    // Create socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error_handling("Socket creation failed");
    }

    // SMTP server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(587); // SMTP port
    inet_pton(AF_INET, smtp_server, &server_addr.sin_addr);

    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("Connection to SMTP server failed");
    }

    // Receive server greeting
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    printf("%s", buffer);

    // Send EHLO command
    send_command(sockfd, "EHLO client.example.com\r\n"); // Replace with your hostname

    // Authenticate with username and password
    // Note: In a real app, use Base64 encoding for username and password
    snprintf(buffer, sizeof(buffer), "AUTH LOGIN\r\n");
    send_command(sockfd, buffer);
    snprintf(buffer, sizeof(buffer), "%s\r\n", username); // Send Base64 encoded username
    send(sockfd, buffer, strlen(buffer), 0);
    snprintf(buffer, sizeof(buffer), "%s\r\n", password); // Send Base64 encoded password
    send(sockfd, buffer, strlen(buffer), 0);
    
    // Send email
    send_email(sockfd, from, to, subject, body);
    
    // Send QUIT command
    send_command(sockfd, "QUIT\r\n");
    
    // Close socket
    close(sockfd);
    return 0;
}