//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void smtp_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void smtp_send_command(int sockfd, const char *command) {
    char buffer[BUFFER_SIZE];
    snprintf(buffer, sizeof(buffer), "%s\r\n", command);
    send(sockfd, buffer, strlen(buffer), 0);

    // Receive server response
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    buffer[BUFFER_SIZE - 1] = '\0';
    printf("Server response: %s", buffer);
}

void smtp_send_email(const char *smtp_server, const char *from, const char *to, const char *subject, const char *body) {
    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        smtp_error("Failed to create socket");
    }

    // Setup server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(smtp_server);

    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        smtp_error("Connection to SMTP server failed");
    }

    // Get server greeting
    smtp_send_command(sockfd, "EHLO localhost");

    // Start MAIL FROM command
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "MAIL FROM:<%s>", from);
    smtp_send_command(sockfd, command);

    // Start RCPT TO command
    snprintf(command, sizeof(command), "RCPT TO:<%s>", to);
    smtp_send_command(sockfd, command);

    // Start DATA command
    smtp_send_command(sockfd, "DATA");
    
    // Send email header and body
    snprintf(command, sizeof(command), "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n.", from, to, subject, body);
    send(sockfd, command, strlen(command), 0);

    // Receive server response to DATA
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    buffer[BUFFER_SIZE - 1] = '\0';
    printf("Server response to DATA: %s", buffer);

    // Finish sending the email
    smtp_send_command(sockfd, "QUIT");

    // Clean up
    close(sockfd);
}

int main() {
    const char *smtp_server = "smtp.example.com";  // Replace with your SMTP server
    const char *from = "sender@example.com";        // Replace with sender's email
    const char *to = "recipient@example.com";       // Replace with recipient's email
    const char *subject = "Hello from SMTP Client";
    const char *body = "This is a test email sent from a simple SMTP client written in C!";

    smtp_send_email(smtp_server, from, to, subject, body);

    return 0;
}