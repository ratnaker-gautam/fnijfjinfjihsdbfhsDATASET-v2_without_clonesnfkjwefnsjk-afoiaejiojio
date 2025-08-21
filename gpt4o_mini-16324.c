//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <fcntl.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024
#define SMTP_SERVER "smtp.example.com"

// Function to create and connect to the SMTP server
int connect_to_smtp(const char *server, int port) {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return -1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, server, &server_addr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        close(sockfd);
        return -1;
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to SMTP server failed");
        close(sockfd);
        return -1;
    }

    return sockfd;
}

// Function to read server response
void read_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer) - 1, 0) < 0) {
        perror("Failed to read response");
    } else {
        printf("Server: %s", buffer);
    }
}

// Function to send a command to the SMTP server
void send_command(int sockfd, const char *command) {
    send(sockfd, command, strlen(command), 0);
    printf("Client: %s", command);
    read_response(sockfd);
}

// Function to send an email
void send_email(const char *from, const char *to, const char *subject, const char *body) {
    int sockfd = connect_to_smtp(SMTP_SERVER, SMTP_PORT);
    if (sockfd < 0) {
        return;
    }

    read_response(sockfd); // Read the server's initial greeting

    send_command(sockfd, "EHLO localhost\r\n");
    send_command(sockfd, "AUTH LOGIN\r\n");

    // Replace YOUR_BASE64_ENCODED_USERNAME and YOUR_BASE64_ENCODED_PASSWORD
    send_command(sockfd, "YOUR_BASE64_ENCODED_USERNAME\r\n");
    send_command(sockfd, "YOUR_BASE64_ENCODED_PASSWORD\r\n");

    send_command(sockfd, "MAIL FROM:<%s>\r\n");
    send_command(sockfd, "RCPT TO:<%s>\r\n");
    send_command(sockfd, "DATA\r\n");
    
    // Sending email subject and body
    char message[BUFFER_SIZE];
    snprintf(message, sizeof(message), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send_command(sockfd, message);

    send_command(sockfd, "QUIT\r\n");
    close(sockfd);
}

int main() {
    const char *from = "sender@example.com";
    const char *to = "recipient@example.com";
    const char *subject = "Test Email from SMTP Client in C";
    const char *body = "This is a test email sent from a simple SMTP client written in C.\nBest,\nYour SMTP Client";

    send_email(from, to, subject, body);
    
    return 0;
}