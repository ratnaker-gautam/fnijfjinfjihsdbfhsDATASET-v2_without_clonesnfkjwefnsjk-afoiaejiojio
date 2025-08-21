//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

// Function to send a command to the SMTP server and read the response
void send_command(int sockfd, const char *cmd, char *response) {
    send(sockfd, cmd, strlen(cmd), 0);
    recv(sockfd, response, BUFFER_SIZE, 0);
}

// Function to send an email using SMTP
void send_email(const char *server, const char *from, const char *to, const char *subject, const char *body) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Resolve server address and port
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(server);

    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to SMTP server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Read the server's response
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);

    // Send HELO command
    send_command(sockfd, "HELO localhost\r\n", buffer);
    printf("%s", buffer);

    // Send MAIL FROM command
    char mail_from[BUFFER_SIZE];
    snprintf(mail_from, sizeof(mail_from), "MAIL FROM:<%s>\r\n", from);
    send_command(sockfd, mail_from, buffer);
    printf("%s", buffer);

    // Send RCPT TO command
    char rcpt_to[BUFFER_SIZE];
    snprintf(rcpt_to, sizeof(rcpt_to), "RCPT TO:<%s>\r\n", to);
    send_command(sockfd, rcpt_to, buffer);
    printf("%s", buffer);

    // Send DATA command
    send_command(sockfd, "DATA\r\n", buffer);
    printf("%s", buffer);

    // Construct and send the email content
    char email[BUFFER_SIZE];
    snprintf(email, sizeof(email), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send_command(sockfd, email, buffer);
    printf("%s", buffer);

    // Send QUIT command
    send_command(sockfd, "QUIT\r\n", buffer);
    printf("%s", buffer);

    // Close the socket
    close(sockfd);
    printf("Email sent successfully!\n");
}

int main() {
    // SMTP server and email details
    const char *smtp_server = "smtp.example.com"; // Replace with actual SMTP server
    const char *from = "sender@example.com";      // Replace with actual sender
    const char *to = "receiver@example.com";      // Replace with actual receiver
    const char *subject = "Test Email";            // Email subject
    const char *body = "This is a test email.";    // Email body

    // Send the email
    send_email(smtp_server, from, to, subject, body);
    
    return 0;
}