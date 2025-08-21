//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void handleError(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

int createSocket(const char *hostname, int port) {
    int sock;
    struct sockaddr_in server_addr;

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        handleError("Socket creation failed");
    }

    // Setting up the server address struct
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    
    // Convert hostname to IP address
    if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0) {
        handleError("Invalid address or address not supported");
    }

    // Connect to the SMTP server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handleError("Connection to the SMTP server failed");
    }

    return sock;
}

void sendCommand(int sock, const char *command, const char *response) {
    char buffer[BUFFER_SIZE];
    send(sock, command, strlen(command), 0);
    send(sock, "\r\n", 2, 0); // SMTP expects CRLF

    // Read response
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);
    if (response != NULL && strncmp(buffer, response, strlen(response)) != 0) {
        fprintf(stderr, "Error with response: %s", buffer);
        exit(EXIT_FAILURE);
    }
}

void sendEmail(int sock, const char *from, const char *to, const char *subject, const char *body) {
    char command[BUFFER_SIZE];

    // Send MAIL FROM command
    snprintf(command, sizeof(command), "MAIL FROM: <%s>", from);
    sendCommand(sock, command, "250");

    // Send RCPT TO command
    snprintf(command, sizeof(command), "RCPT TO: <%s>", to);
    sendCommand(sock, command, "250");

    // Send DATA command
    sendCommand(sock, "DATA", "354");

    // Prepare the email body
    snprintf(command, sizeof(command), "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n.\r\n", from, to, subject, body);
    send(sock, command, strlen(command), 0);

    // Read response for DATA end
    char buffer[BUFFER_SIZE];
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);
}

int main() {
    const char *smtpServer = "your.smtp.server"; // set your SMTP server
    const char *emailFrom = "sender@example.com"; // set the sender email
    const char *emailTo = "recipient@example.com"; // set the recipient email
    const char *emailSubject = "Test Email";
    const char *emailBody = "This is a test email sent from a simple SMTP client in C.";

    // Creating socket and connecting to the SMTP server
    int sock = createSocket(smtpServer, SMTP_PORT);

    // Read server greeting
    char buffer[BUFFER_SIZE];
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);

    // Initiate handshake
    sendCommand(sock, "EHLO localhost", "250");

    // Start the email sending
    sendEmail(sock, emailFrom, emailTo, emailSubject, emailBody);

    // Send QUIT command to close session
    sendCommand(sock, "QUIT", "221");

    // Close the socket
    close(sock);
    return 0;
}