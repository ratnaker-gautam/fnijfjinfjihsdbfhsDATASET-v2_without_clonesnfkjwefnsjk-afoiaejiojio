//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void check_response(int socket, const char *expected_response) {
    char buffer[BUFFER_SIZE];
    recv(socket, buffer, sizeof(buffer) - 1, 0);
    if (strncmp(buffer, expected_response, 3) != 0) {
        printf("Error: %s", buffer);
        exit(EXIT_FAILURE);
    }
}

void send_command(int socket, const char *command) {
    send(socket, command, strlen(command), 0);
    printf("Sent: %s", command);
}

int main() {
    int socket_fd;
    struct sockaddr_in server_address;
    char buffer[BUFFER_SIZE];

    const char *smtp_server = "smtp.example.com";  // Replace with your SMTP server
    const char *username = "your_email@example.com"; // Replace with your email
    const char *password = "your_password";        // Replace with your email password
    const char *recipient = "recipient@example.com"; // Replace with recipient email
    const char *subject = "Test Email from C SMTP Client";
    const char *body = "Hello, this is a test email sent from a C SMTP client.";

    // Create socket
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Specify the address of the SMTP server
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, smtp_server, &server_address.sin_addr);

    // Connect to the SMTP server
    if (connect(socket_fd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    // Check server response (220)
    check_response(socket_fd, "220");
    
    // Send EHLO command
    send_command(socket_fd, "EHLO localhost\r\n");
    check_response(socket_fd, "250");

    // Start the TLS session (if required, else omit)
    send_command(socket_fd, "STARTTLS\r\n");
    check_response(socket_fd, "220");
    
    // Here you would normally initiate TLS handshake
    // For the sake of this example, we won't perform TLS

    // Login with username and password
    char auth_command[BUFFER_SIZE];

    // Base64 encode username
    snprintf(auth_command, sizeof(auth_command), "AUTH LOGIN\r\n");
    send_command(socket_fd, auth_command);
    check_response(socket_fd, "334");

    snprintf(auth_command, sizeof(auth_command), "%s\r\n", "base64_encoded_username"); // Encode and replace
    send_command(socket_fd, auth_command);
    check_response(socket_fd, "334");

    snprintf(auth_command, sizeof(auth_command), "%s\r\n", "base64_encoded_password"); // Encode and replace
    send_command(socket_fd, auth_command);
    check_response(socket_fd, "235");

    // Set the sender and recipient
    snprintf(buffer, sizeof(buffer), "MAIL FROM:<%s>\r\n", username);
    send_command(socket_fd, buffer);
    check_response(socket_fd, "250");

    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", recipient);
    send_command(socket_fd, buffer);
    check_response(socket_fd, "250");

    // Start the message
    send_command(socket_fd, "DATA\r\n");
    check_response(socket_fd, "354");

    // Send the email data
    snprintf(buffer, sizeof(buffer), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send_command(socket_fd, buffer);
    check_response(socket_fd, "250");

    // End the SMTP session
    send_command(socket_fd, "QUIT\r\n");
    check_response(socket_fd, "221");

    // Cleanup
    close(socket_fd);
    printf("Email sent successfully!\n");
    
    return 0;
}