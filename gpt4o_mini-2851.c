//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void send_command(int sockfd, const char *command, char *response) {
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, response, BUFFER_SIZE - 1, 0);
}

void smtp_send_email(const char *smtp_server, const char *from, const char *to, const char *subject, const char *body) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setup the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, smtp_server, &server_addr.sin_addr);

    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to SMTP server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Receive server greeting
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    printf("Server: %s", buffer);

    // Send HELO command
    sprintf(command, "HELO localhost\r\n");
    send_command(sockfd, command, buffer);
    printf("Server: %s", buffer);

    // Send MAIL FROM command
    sprintf(command, "MAIL FROM:<%s>\r\n", from);
    send_command(sockfd, command, buffer);
    printf("Server: %s", buffer);

    // Send RCPT TO command
    sprintf(command, "RCPT TO:<%s>\r\n", to);
    send_command(sockfd, command, buffer);
    printf("Server: %s", buffer);

    // Send DATA command
    send_command(sockfd, "DATA\r\n", buffer);
    printf("Server: %s", buffer);

    // Send email body
    sprintf(command, "Subject: %s\r\n%s\r\n.\r\n", subject, body);
    send_command(sockfd, command, buffer);
    printf("Server: %s", buffer);

    // Send QUIT command
    send_command(sockfd, "QUIT\r\n", buffer);
    printf("Server: %s", buffer);

    // Close the socket
    close(sockfd);
}

int main() {
    const char *smtp_server = "smtp.example.com"; // replace with your SMTP server
    const char *from = "sender@example.com"; // replace with your email
    const char *to = "recipient@example.com"; // replace with recipient email
    const char *subject = "Test Email";
    const char *body = "Hello,\nThis is a test email sent from a C email client.\nBest Regards.";

    smtp_send_email(smtp_server, from, to, subject, body);

    return 0;
}