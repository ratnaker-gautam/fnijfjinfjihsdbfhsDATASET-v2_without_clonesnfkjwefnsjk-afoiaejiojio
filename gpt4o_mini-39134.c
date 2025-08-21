//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_LINE 1024
#define SMTP_PORT 587

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *cmd, const char *response_expected) {
    char buffer[MAX_LINE];
    send(sockfd, cmd, strlen(cmd), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    buffer[sizeof(buffer) - 1] = '\0';
    printf("Server: %s", buffer);
    if (strstr(buffer, response_expected) == NULL) {
        fprintf(stderr, "SMTP command error: %s\n", buffer);
        close(sockfd);
        exit(EXIT_FAILURE);
    }
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    const char *smtp_server = "smtp.example.com"; // Change this to actual SMTP server
    const char *from = "from@example.com"; // Sender email address
    const char *to = "to@example.com"; // Receiver email address
    const char *username = "username"; // SMTP username
    const char *password = "password"; // SMTP password
    char email_body[MAX_LINE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error("Error opening socket");

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, smtp_server, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        error("Error connecting to SMTP server");

    // Receive server greeting
    char buffer[MAX_LINE];
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    buffer[sizeof(buffer) - 1] = '\0';
    printf("Server: %s", buffer);
    
    // Send HELO command
    send_command(sockfd, "HELO localhost\r\n", "250");
    
    // Send AUTH LOGIN command
    send_command(sockfd, "AUTH LOGIN\r\n", "334");
    
    // Send username
    char encoded_username[MAX_LINE];
    snprintf(encoded_username, sizeof(encoded_username), "%s\r\n", username);
    send(sockfd, encoded_username, strlen(encoded_username), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    buffer[sizeof(buffer) - 1] = '\0';
    printf("Server: %s", buffer);
    
    // Send password
    char encoded_password[MAX_LINE];
    snprintf(encoded_password, sizeof(encoded_password), "%s\r\n", password);
    send(sockfd, encoded_password, strlen(encoded_password), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    buffer[sizeof(buffer) - 1] = '\0';
    printf("Server: %s", buffer);

    // Send MAIL FROM command
    char mail_from_command[MAX_LINE];
    snprintf(mail_from_command, sizeof(mail_from_command), "MAIL FROM: <%s>\r\n", from);
    send_command(sockfd, mail_from_command, "250");
    
    // Send RCPT TO command
    char rcpt_to_command[MAX_LINE];
    snprintf(rcpt_to_command, sizeof(rcpt_to_command), "RCPT TO: <%s>\r\n", to);
    send_command(sockfd, rcpt_to_command, "250");
    
    // Send DATA command
    send_command(sockfd, "DATA\r\n", "354");

    // Prepare email message
    snprintf(email_body, sizeof(email_body),
             "Subject: Test Email\r\n"
             "From: %s\r\n"
             "To: %s\r\n"
             "\r\n"
             "This is a test email sent from C program.\r\n"
             ".\r\n", from, to);
    
    // Send email body
    send(sockfd, email_body, strlen(email_body), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    buffer[sizeof(buffer) - 1] = '\0';
    printf("Server: %s", buffer);

    // Send QUIT command
    send_command(sockfd, "QUIT\r\n", "221");

    close(sockfd);
    printf("Email sent successfully!\n");
    return 0;
}