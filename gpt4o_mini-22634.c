//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int create_socket(const char *server_ip) {
    int sockfd;
    struct sockaddr_in server_addr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("Could not create socket");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection failed");
    }

    return sockfd;
}

void send_command(int sockfd, const char *cmd) {
    char buffer[BUFFER_SIZE];
    send(sockfd, cmd, strlen(cmd), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("Server: %s", buffer);
}

void send_email(int sockfd, const char *from, const char *to, const char *subject, const char *body) {
    char buffer[BUFFER_SIZE];

    send_command(sockfd, "EHLO example.com\r\n");
    send_command(sockfd, "AUTH LOGIN\r\n");

    // In a real implementation, you would need to provide base64 encoding for the username and password.
    send_command(sockfd, "YXV0b3VzZXJuYW1l\r\n");  // Base64 for "username"
    send_command(sockfd, "cGFzc3dvcmQ=\r\n");  // Base64 for "password"

    send_command(sockfd, "MAIL FROM:<");
    strcat(buffer, from);
    strcat(buffer, ">\r\n");
    send_command(sockfd, buffer);

    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", to);
    send_command(sockfd, buffer);

    send_command(sockfd, "DATA\r\n");

    snprintf(buffer, sizeof(buffer),
             "Subject: %s\r\n"
             "From: %s\r\n"
             "To: %s\r\n"
             "\r\n"
             "%s\r\n"
             ".\r\n",
             subject, from, to, body);
    send_command(sockfd, buffer);

    send_command(sockfd, "QUIT\r\n");
}

int main() {
    const char *server_ip = "smtp.example.com"; // replace with your SMTP server IP or domain
    const char *from = "user@example.com"; // Replace with your email
    const char *to = "recipient@example.com"; // Replace with the recipient's email
    const char *subject = "Test Email";
    const char *body = "Hello! This is a test email sent from my SMTP client.";

    int sockfd = create_socket(server_ip);

    send_email(sockfd, from, to, subject, body);

    close(sockfd);
    return 0;
}