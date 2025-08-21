//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_PORT 25
#define BUFFER_SIZE 1024

void send_command(int sockfd, const char *cmd) {
    char buffer[BUFFER_SIZE];
    send(sockfd, cmd, strlen(cmd), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("%s", buffer);
}

int main() {
    const char *smtp_server = "smtp.example.com";
    const char *from = "you@example.com";
    const char *to = "recipient@example.com";
    const char *subject = "Test email";
    const char *message_body = "Hello, this is a test email sent from my C email client.";

    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, smtp_server, &server_addr.sin_addr);

    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to the SMTP server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Read server response
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("%s", buffer);

    // Send HELO command
    send_command(sockfd, "HELO localhost\r\n");

    // Send MAIL FROM command
    char mail_from_cmd[BUFFER_SIZE];
    snprintf(mail_from_cmd, sizeof(mail_from_cmd), "MAIL FROM:<%s>\r\n", from);
    send_command(sockfd, mail_from_cmd);

    // Send RCPT TO command
    char rcpt_to_cmd[BUFFER_SIZE];
    snprintf(rcpt_to_cmd, sizeof(rcpt_to_cmd), "RCPT TO:<%s>\r\n", to);
    send_command(sockfd, rcpt_to_cmd);

    // Send DATA command
    send_command(sockfd, "DATA\r\n");

    // Prepare email message
    char email_message[BUFFER_SIZE];
    snprintf(email_message, sizeof(email_message), "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n.\r\n", from, to, subject, message_body);

    // Send email message
    send(sockfd, email_message, strlen(email_message), 0);

    // Read response
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("%s", buffer);

    // Send QUIT command
    send_command(sockfd, "QUIT\r\n");

    // Close the socket
    close(sockfd);
    
    return 0;
}