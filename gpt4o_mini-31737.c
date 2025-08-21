//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <errno.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void smtp_send_command(int socket_fd, const char *command, const char *expected_response) {
    char buffer[BUFFER_SIZE];
    send(socket_fd, command, strlen(command), 0);
    send(socket_fd, "\r\n", 2, 0);
    recv(socket_fd, buffer, BUFFER_SIZE - 1, 0);
    
    // Check for expected response
    if (strncmp(buffer, expected_response, 3) != 0) {
        fprintf(stderr, "Unexpected response: %s\n", buffer);
        exit(EXIT_FAILURE);
    }
}

void smtp_client(const char *server, const char *email, const char *password, const char *to, const char *subject, const char *body) {
    struct sockaddr_in server_address;
    int socket_fd;
    
    // Create socket
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, server, &server_address.sin_addr);

    // Connect to the SMTP server
    if (connect(socket_fd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Connection to the server failed");
        close(socket_fd);
        exit(EXIT_FAILURE);
    }

    // Reading server response
    char buffer[BUFFER_SIZE];
    recv(socket_fd, buffer, BUFFER_SIZE - 1, 0);
    printf("Server response: %s", buffer);

    // HELO command
    smtp_send_command(socket_fd, "EHLO localhost", "250");

    // Authenticate
    smtp_send_command(socket_fd, "AUTH LOGIN", "334");
    smtp_send_command(socket_fd, email, "334");
    smtp_send_command(socket_fd, password, "235");

    // Send MAIL FROM
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "MAIL FROM: <%s>", email);
    smtp_send_command(socket_fd, command, "250");

    // Send RCPT TO
    snprintf(command, sizeof(command), "RCPT TO: <%s>", to);
    smtp_send_command(socket_fd, command, "250");

    // Send DATA
    smtp_send_command(socket_fd, "DATA", "354");

    // Send email headers and body
    snprintf(command, sizeof(command), "Subject: %s\r\n\r\n%s\r\n.", subject, body);
    send(socket_fd, command, strlen(command), 0);

    // Wait for response after DATA
    recv(socket_fd, buffer, BUFFER_SIZE - 1, 0);
    printf("Server response after DATA: %s", buffer);

    // Send QUIT command
    smtp_send_command(socket_fd, "QUIT", "221");

    // Close the socket
    close(socket_fd);
}

int main() {
    // SMTP server configuration and email details
    const char *server = "smtp.example.com"; // Change to actual SMTP server
    const char *email = "your_email@example.com"; // Change to your email
    const char *password = "your_password"; // Change to your password
    const char *to = "recipient@example.com"; // Change to recipient email
    const char *subject = "Test Email from C SMTP Client";
    const char *body = "Hello! This is a test email sent from a C SMTP client.";

    // Send the email
    smtp_client(server, email, password, to, subject, body);

    printf("Email sent successfully.\n");
    return 0;
}