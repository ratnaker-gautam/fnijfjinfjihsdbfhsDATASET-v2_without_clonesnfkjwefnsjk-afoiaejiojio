//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_SERVER "smtp.example.com"
#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void error_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *cmd) {
    send(sockfd, cmd, strlen(cmd), 0);
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server Response: %s", buffer);
}

void authenticate(int sockfd, const char *username, const char *password) {
    char command[BUFFER_SIZE];
    
    // Send AUTH LOGIN command
    send_command(sockfd, "AUTH LOGIN\r\n");
    
    // Send username (base64 encoded)
    snprintf(command, sizeof(command), "%s\r\n", username);
    send_command(sockfd, command);
    
    // Send password (base64 encoded)
    snprintf(command, sizeof(command), "%s\r\n", password);
    send_command(sockfd, command);
}

void send_email(int sockfd, const char *from, const char *to, const char *subject, const char *body) {
    char command[BUFFER_SIZE];
    
    // MAIL FROM
    snprintf(command, sizeof(command), "MAIL FROM:<%s>\r\n", from);
    send_command(sockfd, command);
    
    // RCPT TO
    snprintf(command, sizeof(command), "RCPT TO:<%s>\r\n", to);
    send_command(sockfd, command);
    
    // DATA
    send_command(sockfd, "DATA\r\n");
    
    // Email Content
    snprintf(command, sizeof(command), "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, from, to, body);
    send_command(sockfd, command);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    
    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error_exit("Socket creation failed");
    }
    
    // Initialize server address struct
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    
    // Convert IPv4 address from text to binary form
    if (inet_pton(AF_INET, SMTP_SERVER, &server_addr.sin_addr) <= 0) {
        close(sockfd);
        error_exit("Invalid address or address not supported");
    }
    
    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        close(sockfd);
        error_exit("Connection to SMTP server failed");
    }
    
    // Read server greeting
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server Greeting: %s", buffer);
    
    // Authenticate
    const char *username = "your_username";  // Replace with actual username
    const char *password = "your_password";  // Replace with actual password
    authenticate(sockfd, username, password);
    
    // Set email fields
    const char *from = "sender@example.com";  // Replace with your email
    const char *to = "recipient@example.com"; // Replace with recipient's email
    const char *subject = "Test Email";
    const char *body = "Hello, this is a test email sent from my C SMTP client!";
    
    // Send email
    send_email(sockfd, from, to, subject, body);
    
    // Close the connection
    send_command(sockfd, "QUIT\r\n");
    close(sockfd);
    
    return 0;
}