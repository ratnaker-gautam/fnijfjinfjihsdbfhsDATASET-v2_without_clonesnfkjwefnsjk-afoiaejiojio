//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_SERVER "smtp.example.com" // Replace with your SMTP server
#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void send_command(int sockfd, const char *command, const char *response_code) {
    char buffer[BUFFER_SIZE];
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    if (strncmp(buffer, response_code, 3) != 0) {
        printf("Error: %s\n", buffer);
        exit(EXIT_FAILURE);
    }
}

void send_email(const char *from, const char *to, const char *subject, const char *body) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setup server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace with your server IP or use gethostbyname(SMTP_SERVER)

    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to the server failed");
        exit(EXIT_FAILURE);
    }

    // Ensure we received the server's greeting
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Send HELO command
    send_command(sockfd, "HELO client.example.com\r\n", "250");

    // Send MAIL FROM command
    snprintf(buffer, sizeof(buffer), "MAIL FROM:<%s>\r\n", from);
    send_command(sockfd, buffer, "250");

    // Send RCPT TO command
    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", to);
    send_command(sockfd, buffer, "250");

    // Send DATA command
    send_command(sockfd, "DATA\r\n", "354");

    // Send email headers and body
    snprintf(buffer, sizeof(buffer), "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, from, to, body);
    send(sockfd, buffer, strlen(buffer), 0);

    // Wait for the response after sending data
    recv(sockfd, buffer, sizeof(buffer), 0);
    if (strncmp(buffer, "250", 3) != 0) {
        printf("Error while sending email: %s\n", buffer);
        exit(EXIT_FAILURE);
    }

    // Send QUIT command to close the connection
    send_command(sockfd, "QUIT\r\n", "221");

    // Close the socket
    close(sockfd);
    printf("Email sent successfully!\n");
}

int main() {
    const char *from = "you@example.com";  // Change to sender's email
    const char *to = "recipient@example.com"; // Change to recipient's email
    const char *subject = "Test Email from C Client";
    const char *body = "Hello,\nThis is a test email sent from a C program!\nBest regards,\nC Email Client";

    send_email(from, to, subject, body);

    return 0;
}