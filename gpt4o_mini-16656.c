//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void connect_to_smtp_server(int *sockfd, const char *smtp_server) {
    struct sockaddr_in server_addr;

    // Create socket
    if ((*sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Define server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);

    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, smtp_server, &server_addr.sin_addr) <= 0) {
        perror("Invalid address/Address not supported");
        exit(EXIT_FAILURE);
    }

    // Connect to the SMTP server
    if (connect(*sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to SMTP server: %s\n", smtp_server);
}

void send_command(int sockfd, const char *cmd) {
    send(sockfd, cmd, strlen(cmd), 0);
    char buffer[BUFFER_SIZE];

    // Receive the response
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    buffer[BUFFER_SIZE - 1] = '\0';  // Null-terminate buffer
    printf("%s", buffer);
}

void send_email(int sockfd, const char *from, const char *to, const char *subject, const char *body) {
    char command[BUFFER_SIZE];

    // Send HELO command
    send_command(sockfd, "HELO localhost\r\n");

    // Send MAIL FROM
    snprintf(command, sizeof(command), "MAIL FROM:<%s>\r\n", from);
    send_command(sockfd, command);

    // Send RCPT TO
    snprintf(command, sizeof(command), "RCPT TO:<%s>\r\n", to);
    send_command(sockfd, command);

    // Send DATA
    send_command(sockfd, "DATA\r\n");

    // Send email headers and body
    snprintf(command, sizeof(command), "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n.\r\n", from, to, subject, body);
    send(sockfd, command, strlen(command), 0);

    // Receive response
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    buffer[BUFFER_SIZE - 1] = '\0';  // Null-terminate buffer
    printf("%s", buffer);

    // Quit the session
    send_command(sockfd, "QUIT\r\n");
}

int main() {
    int sockfd;
    const char *smtp_server = "smtp.example.com"; // Replace with your SMTP server
    const char *from = "sender@example.com";       // Replace with sender email
    const char *to = "recipient@example.com";      // Replace with recipient email
    const char *subject = "Test Email";
    const char *body = "This is a test email sent from a C program!";

    // Connect to SMTP server
    connect_to_smtp_server(&sockfd, smtp_server);

    // Send email
    send_email(sockfd, from, to, subject, body);

    // Close socket
    close(sockfd);
    return 0;
}