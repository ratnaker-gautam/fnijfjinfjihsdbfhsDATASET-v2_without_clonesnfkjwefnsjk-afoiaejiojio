//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *command) {
    send(sockfd, command, strlen(command), 0);
    char response[BUFFER_SIZE] = {0};
    recv(sockfd, response, BUFFER_SIZE - 1, 0);
    printf("Response: %s", response);
}

int main() {
    const char *smtp_server = "smtp.example.com";  // Replace with your SMTP server
    const char *username = "your_email@example.com"; // Replace with your email
    const char *password = "your_password"; // Replace with your password
    const char *to_email = "recipient@example.com"; // Recipient's email
    const char *subject = "Test Email from SMTP Client";
    const char *body = "Hello! This is a test email sent from my SMTP client.";

    int sockfd;
    struct sockaddr_in server_addr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        handle_error("Socket creation failed");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);

    if (inet_pton(AF_INET, smtp_server, &server_addr.sin_addr) <= 0) {
        handle_error("Invalid address/ Address not supported");
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handle_error("Connection to SMTP server failed");
    }

    recv(sockfd, NULL, 0, 0); // Ignore the initial greeting

    send_command(sockfd, "EHLO localhost\r\n");
    send_command(sockfd, "AUTH LOGIN\r\n");
    
    // Encode the username and password in base64
    char cmd[BUFFER_SIZE];
    snprintf(cmd, sizeof(cmd), "%s\r\n", username); // Username
    send(sockfd, cmd, strlen(cmd), 0);
    
    snprintf(cmd, sizeof(cmd), "%s\r\n", password); // Password
    send(sockfd, cmd, strlen(cmd), 0);

    send_command(sockfd, "MAIL FROM:<your_email@example.com>\r\n");
    send_command(sockfd, "RCPT TO:<recipient@example.com>\r\n");
    send_command(sockfd, "DATA\r\n");

    snprintf(cmd, sizeof(cmd), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send(sockfd, cmd, strlen(cmd), 0);

    send_command(sockfd, "QUIT\r\n");

    close(sockfd);
    return 0;
}