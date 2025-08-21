//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void send_command(int sockfd, const char *cmd) {
    send(sockfd, cmd, strlen(cmd), 0);
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    buffer[strcspn(buffer, "\r\n")] = 0;  // Remove newline characters
    printf("Response: %s\n", buffer);
}

void send_email(const char *server, const char *from, const char *to, const char *subject, const char *body) {
    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Server address setup
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, server, &server_addr.sin_addr);

    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to SMTP server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Read banner
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    buffer[strcspn(buffer, "\r\n")] = 0;
    printf("Banner: %s\n", buffer);

    // Say HELO
    send_command(sockfd, "HELO localhost\r\n");

    // Specify the sender
    char from_cmd[BUFFER_SIZE];
    snprintf(from_cmd, sizeof(from_cmd), "MAIL FROM:<%s>\r\n", from);
    send_command(sockfd, from_cmd);

    // Specify the recipient
    char to_cmd[BUFFER_SIZE];
    snprintf(to_cmd, sizeof(to_cmd), "RCPT TO:<%s>\r\n", to);
    send_command(sockfd, to_cmd);

    // Start sending data
    send_command(sockfd, "DATA\r\n");

    // Construct email
    char email[BUFFER_SIZE];
    snprintf(email, sizeof(email),
             "Subject: %s\r\n"
             "From: %s\r\n"
             "To: %s\r\n"
             "\r\n"
             "%s\r\n"
             ".\r\n",
             subject, from, to, body);
    send(sockfd, email, strlen(email), 0);
    
    // Wait for response
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    buffer[strcspn(buffer, "\r\n")] = 0;
    printf("Response after sending email: %s\n", buffer);

    // Close the connection
    send_command(sockfd, "QUIT\r\n");
    close(sockfd);
}

int main() {
    const char *smtp_server = "smtp.example.com";
    const char *from_email = "sender@example.com";
    const char *to_email = "recipient@example.com";
    const char *subject = "Test Email";
    const char *body = "This is a test email sent from my simple SMTP client.";

    send_email(smtp_server, from_email, to_email, subject, body);

    return 0;
}