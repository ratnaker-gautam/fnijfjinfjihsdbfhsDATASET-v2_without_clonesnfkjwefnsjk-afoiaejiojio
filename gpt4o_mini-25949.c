//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define SMTP_SERVER "smtp.example.com" // Replace with your SMTP server
#define SMTP_PORT 587
#define EMAIL_FROM "you@example.com"    // Replace with your email
#define EMAIL_TO "recipient@example.com" // Replace with recipient's email
#define EMAIL_SUBJECT "Test Email"
#define EMAIL_BODY "This is a test email sent from a simple C SMTP client."

void send_command(int sock, const char *cmd) {
    char buffer[BUFFER_SIZE];
    send(sock, cmd, strlen(cmd), 0);
    recv(sock, buffer, sizeof(buffer) - 1, 0);
    printf("%s", buffer);
}

int main() {
    int sock;
    struct sockaddr_in server;
    char buffer[BUFFER_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Could not create socket");
        return 1;
    }
    
    // Prepare the sockaddr_in structure
    server.sin_family = AF_INET;
    server.sin_port = htons(SMTP_PORT);
    server.sin_addr.s_addr = inet_addr("192.0.2.0"); // replace with actual SMTP server IP

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection failed");
        return 1;
    }

    // Receive the server greeting
    recv(sock, buffer, sizeof(buffer) - 1, 0);
    printf("%s", buffer);

    // Send HELO command
    send_command(sock, "HELO localhost\r\n");
    
    // Start TLS (just an example, usually you'd handle SSL separately)
    send_command(sock, "STARTTLS\r\n");

    // Authentication
    // Here, replace with base64 encoded username and password 
    // This is a simplification and may not work directly
    send_command(sock, "AUTH LOGIN\r\n");
    send_command(sock, "BASE64_USERNAME\r\n");
    send_command(sock, "BASE64_PASSWORD\r\n");

    // Set sender and recipient
    snprintf(buffer, sizeof(buffer), "MAIL FROM:<%s>\r\n", EMAIL_FROM);
    send_command(sock, buffer);
    
    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", EMAIL_TO);
    send_command(sock, buffer);

    // Send DATA command
    send_command(sock, "DATA\r\n");

    // Compose the email
    snprintf(buffer, sizeof(buffer),
             "From: %s\r\n"
             "To: %s\r\n"
             "Subject: %s\r\n"
             "\r\n"
             "%s\r\n"
             ".\r\n",
             EMAIL_FROM, EMAIL_TO, EMAIL_SUBJECT, EMAIL_BODY);

    // Send the email data
    send(sock, buffer, strlen(buffer), 0);

    // End of message
    recv(sock, buffer, sizeof(buffer) - 1, 0);
    printf("%s", buffer);

    // Close the connection with QUIT command
    send_command(sock, "QUIT\r\n");

    // Close the socket
    close(sock);
    return 0;
}