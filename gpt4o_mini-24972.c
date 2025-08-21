//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_command(int sockfd, const char *command) {
    send(sockfd, command, strlen(command), 0);
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    buffer[sizeof(buffer) - 1] = '\0';  // Null-terminate the buffer
    printf("%s", buffer);
}

int create_smtp_connection(const char *smtp_server) {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Error creating socket");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, smtp_server, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to SMTP server failed");
    }

    return sockfd;
}

void send_email(int sockfd, const char *from, const char *to, const char *subject, const char *body) {
    char command[BUFFER_SIZE];

    // HELO command
    send_command(sockfd, "HELO localhost\r\n");

    // MAIL FROM command
    snprintf(command, sizeof(command), "MAIL FROM:<%s>\r\n", from);
    send_command(sockfd, command);

    // RCPT TO command
    snprintf(command, sizeof(command), "RCPT TO:<%s>\r\n", to);
    send_command(sockfd, command);

    // DATA command
    send_command(sockfd, "DATA\r\n");
    
    // Email headers and body
    snprintf(command, sizeof(command),
             "From: %s\r\n"
             "To: %s\r\n"
             "Subject: %s\r\n\r\n"
             "%s\r\n.\r\n",
             from, to, subject, body);
    
    send(sockfd, command, strlen(command), 0);
    send_command(sockfd, "");

    // QUIT command
    send_command(sockfd, "QUIT\r\n");
}

int main() {
    const char *smtp_server = "smtp.example.com"; // Replace with your SMTP server
    const char *from = "sender@example.com";       // Replace with sender email
    const char *to = "receiver@example.com";        // Replace with receiver email
    const char *subject = "Test Email";
    const char *body = "This is a test email sent from a simple SMTP client in C.";

    int sockfd = create_smtp_connection(smtp_server);
    send_email(sockfd, from, to, subject, body);

    close(sockfd);

    printf("Email sent successfully!\n");
    return 0;
}