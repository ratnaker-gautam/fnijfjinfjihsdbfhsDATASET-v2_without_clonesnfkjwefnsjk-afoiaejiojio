//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int smtp_connect(const char *server) {
    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Unable to open socket");
    }

    // Define the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    
    if (inet_pton(AF_INET, server, &server_addr.sin_addr) <= 0) {
        error("Invalid address or address not supported");
    }

    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to the server failed");
    }

    return sockfd;
}

void smtp_send_command(int sockfd, const char *cmd) {
    char buffer[BUFFER_SIZE];
    
    // Send command
    if (send(sockfd, cmd, strlen(cmd), 0) < 0) {
        error("Failed to send command");
    }

    // Receive response
    memset(buffer, 0, BUFFER_SIZE);
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    
    printf("Server response: %s", buffer);
}

void smtp_send_email(int sockfd, const char *from, const char *to, const char *subject, const char *message) {
    char command[BUFFER_SIZE];
    
    // Starting SMTP conversation
    smtp_send_command(sockfd, "HELO localhost\r\n");
    
    // Set sender
    snprintf(command, sizeof(command), "MAIL FROM:<%s>\r\n", from);
    smtp_send_command(sockfd, command);
    
    // Set recipient
    snprintf(command, sizeof(command), "RCPT TO:<%s>\r\n", to);
    smtp_send_command(sockfd, command);
    
    // Begin message
    smtp_send_command(sockfd, "DATA\r\n");
    
    // Send headers and message content
    snprintf(command, sizeof(command), "Subject: %s\r\n", subject);
    send(sockfd, command, strlen(command), 0);
    send(sockfd, "From: ", 6, 0);
    send(sockfd, from, strlen(from), 0);
    send(sockfd, "\r\n", 2, 0);
    send(sockfd, "To: ", 4, 0);
    send(sockfd, to, strlen(to), 0);
    send(sockfd, "\r\n\r\n", 4, 0);
    send(sockfd, message, strlen(message), 0);
    
    // End message
    smtp_send_command(sockfd, "\r\n.\r\n");
    
    // Close the SMTP connection
    smtp_send_command(sockfd, "QUIT\r\n");
}

int main() {
    const char *server = "127.0.0.1"; // Change to your SMTP server address
    const char *from = "sender@example.com";
    const char *to = "recipient@example.com";
    const char *subject = "Test Email";
    const char *message = "Hello! This is a test email sent by a C SMTP client.";

    // Connect to SMTP server
    int sockfd = smtp_connect(server);

    // Send email
    smtp_send_email(sockfd, from, to, subject, message);

    // Close the socket
    close(sockfd);

    return 0;
}