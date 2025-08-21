//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

// Function prototypes
int connect_to_smtp(const char *smtp_server);
void send_smtp_command(int socket, const char *command, const char *response);
void authenticate_smtp(int socket, const char *username, const char *password);
void send_email(int socket, const char *from, const char *to, const char *subject, const char *body);

int main() {
    const char *smtp_server = "smtp.example.com"; // Change to your SMTP server
    const char *username = "your_username";       // Change to your username
    const char *password = "your_password";       // Change to your password
    const char *from = "sender@example.com";      // Change to sender's email address
    const char *to = "recipient@example.com";     // Change to recipient's email address
    const char *subject = "Test Email";
    const char *body = "Hello, this is a test email sent using a C SMTP client.";

    int socket = connect_to_smtp(smtp_server);
    if (socket < 0) {
        fprintf(stderr, "Failed to connect to SMTP server.\n");
        return EXIT_FAILURE;
    }

    authenticate_smtp(socket, username, password);
    send_email(socket, from, to, subject, body);

    close(socket);
    return EXIT_SUCCESS;
}

// Connect to the SMTP server
int connect_to_smtp(const char *smtp_server) {
    int socket_fd;
    struct sockaddr_in server_addr;

    // Creating socket
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("Socket creation failed");
        return -1;
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(smtp_server);

    // Connecting to the SMTP server
    if (connect(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(socket_fd);
        return -1;
    }

    // Receive server response
    char buffer[BUFFER_SIZE];
    recv(socket_fd, buffer, sizeof(buffer) - 1, 0);
    printf("Server: %s", buffer);

    return socket_fd;
}

// Send an SMTP command and check the response
void send_smtp_command(int socket, const char *command, const char *response) {
    char buffer[BUFFER_SIZE];

    // Send the command
    send(socket, command, strlen(command), 0);
    send(socket, "\r\n", 2, 0);

    // Receive the response
    recv(socket, buffer, sizeof(buffer) - 1, 0);
    printf("Server: %s", buffer);

    if (response && strncmp(buffer, response, strlen(response)) != 0) {
        fprintf(stderr, "Unexpected response: %s\n", buffer);
        exit(EXIT_FAILURE);
    }
}

// Authenticate to the SMTP server
void authenticate_smtp(int socket, const char *username, const char *password) {
    // Start the authentication process
    send_smtp_command(socket, "EHLO localhost", "250");

    // Authentication using PLAIN (not recommended for production)
    send_smtp_command(socket, "AUTH PLAIN", "235");
    // Encode username and password in base64
    char auth_data[BUFFER_SIZE];
    sprintf(auth_data, "%s\0%s\0%s", username, username, password);
    send(socket, auth_data, strlen(auth_data), 0);
    send(socket, "\r\n", 2, 0);
}

// Send an email
void send_email(int socket, const char *from, const char *to, const char *subject, const char *body) {
    send_smtp_command(socket, "MAIL FROM: <sender@example.com>", "250");
    send_smtp_command(socket, "RCPT TO: <recipient@example.com>", "250");
    send_smtp_command(socket, "DATA", "354");

    // Prepare the email body
    char email[BUFFER_SIZE];
    sprintf(email, "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, from, to, body);
    send(socket, email, strlen(email), 0);

    send_smtp_command(socket, ".", "250");
    send_smtp_command(socket, "QUIT", "221");
}