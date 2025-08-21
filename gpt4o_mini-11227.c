//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <errno.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void handle_error(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void send_command(int socket, const char *command) {
    char buffer[BUFFER_SIZE];
    snprintf(buffer, BUFFER_SIZE, "%s\r\n", command);

    if (send(socket, buffer, strlen(buffer), 0) == -1) {
        handle_error("Error sending command");
    }

    // Read server response
    recv(socket, buffer, BUFFER_SIZE - 1, 0);
    printf("Response: %s", buffer);
}

void smtp_send_email(const char *server, const char *from, const char *to, const char *subject, const char *body) {
    int sock;
    struct sockaddr_in server_addr;

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        handle_error("Socket creation error");
    }

    // Prepare server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    
    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, server, &server_addr.sin_addr) <= 0) {
        handle_error("Invalid address/Address not supported");
    }

    // Connect to SMTP server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handle_error("Connection Failed");
    }

    // Read server greeting
    char buffer[BUFFER_SIZE];
    recv(sock, buffer, BUFFER_SIZE - 1, 0);
    printf("Initial Response: %s", buffer);

    // Send HELO command
    send_command(sock, "HELO localhost");

    // Send MAIL FROM command
    char mail_from_cmd[BUFFER_SIZE];
    snprintf(mail_from_cmd, BUFFER_SIZE, "MAIL FROM:<%s>", from);
    send_command(sock, mail_from_cmd);

    // Send RCPT TO command
    char rcpt_to_cmd[BUFFER_SIZE];
    snprintf(rcpt_to_cmd, BUFFER_SIZE, "RCPT TO:<%s>", to);
    send_command(sock, rcpt_to_cmd);

    // Send DATA command
    send_command(sock, "DATA");

    // Send email data
    char email_data[BUFFER_SIZE];
    snprintf(email_data, BUFFER_SIZE,
        "Subject: %s\r\n"
        "From: %s\r\n"
        "To: %s\r\n"
        "\r\n"
        "%s\r\n"
        ".\r\n", subject, from, to, body);
    
    if (send(sock, email_data, strlen(email_data), 0) == -1) {
        handle_error("Error sending email data");
    }

    // Read response to DATA
    recv(sock, buffer, BUFFER_SIZE - 1, 0);
    printf("Response: %s", buffer);

    // Send QUIT command
    send_command(sock, "QUIT");

    // Close the socket
    close(sock);
}

int main() {
    const char *smtp_server = "smtp.example.com"; // Change this to your SMTP server
    const char *from_address = "sender@example.com"; // Sender email
    const char *to_address = "recipient@example.com"; // Recipient email
    const char *email_subject = "Test Email";
    const char *email_body = "This is a test email sent from a simple SMTP client in C.";

    smtp_send_email(smtp_server, from_address, to_address, email_subject, email_body);

    return 0;
}