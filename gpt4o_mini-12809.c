//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void die(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void smtp_send_command(int socket, const char *command) {
    send(socket, command, strlen(command), 0);
    printf("Sent: %s", command);
    
    char buffer[BUFFER_SIZE];
    recv(socket, buffer, BUFFER_SIZE - 1, 0);
    printf("Response: %s", buffer);
}

int main() {
    const char *smtp_server = "smtp.example.com"; // Replace with your SMTP server
    int socket_desc;
    struct sockaddr_in server;

    // Creating socket
    socket_desc = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_desc == -1) {
        die("Could not create socket");
    }
    
    // Configure server address
    server.sin_family = AF_INET;
    server.sin_port = htons(SMTP_PORT);
    server.sin_addr.s_addr = inet_addr("192.168.0.1"); // Replace with the SMTP server IP

    // Connecting to SMTP server
    if (connect(socket_desc, (struct sockaddr*)&server, sizeof(server)) < 0) {
        die("Connection failed");
    }

    smtp_send_command(socket_desc, "EHLO localhost\r\n");

    // Auth if needed
    smtp_send_command(socket_desc, "AUTH LOGIN\r\n");
    smtp_send_command(socket_desc, "dXNlcm5hbWU=\r\n"); // Base64 encoded username
    smtp_send_command(socket_desc, "cGFzc3dvcmQ=\r\n"); // Base64 encoded password

    // Send MAIL FROM
    smtp_send_command(socket_desc, "MAIL FROM:<you@example.com>\r\n");

    // Send RCPT TO
    smtp_send_command(socket_desc, "RCPT TO:<recipient@example.com>\r\n");

    // Send DATA
    smtp_send_command(socket_desc, "DATA\r\n");

    // Prepare message
    char message[BUFFER_SIZE];
    snprintf(message, sizeof(message),
        "To: recipient@example.com\r\n"
        "From: you@example.com\r\n"
        "Subject: Test Email\r\n"
        "\r\n"
        "Hello, this is a test email sent from an SMTP client written in C!\r\n"
        ".\r\n");
    
    // Send the message
    send(socket_desc, message, strlen(message), 0);
    printf("Sent message:\n%s", message);

    // Send QUIT command
    smtp_send_command(socket_desc, "QUIT\r\n");

    // Close the socket
    close(socket_desc);
    printf("Connection closed.\n");

    return 0;
}