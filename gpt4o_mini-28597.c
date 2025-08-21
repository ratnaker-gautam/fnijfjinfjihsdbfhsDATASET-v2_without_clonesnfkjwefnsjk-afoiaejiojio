//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

// SMTP server and port details
#define SMTP_SERVER "smtp.example.com" 
#define SMTP_PORT 587

// Function prototypes
void sendEmail(const char* from, const char* to, const char* subject, const char* body);
void handleError(const char* errorMsg);

int main() {
    const char* from = "user@example.com"; // Sender's email
    const char* to = "recipient@example.com"; // Recipient's email
    const char* subject = "Test Email from SMTP Client";
    const char* body = "Hello! This is a test email sent from a simple SMTP client in C.";

    sendEmail(from, to, subject, body);
    
    return 0;
}

void sendEmail(const char* from, const char* to, const char* subject, const char* body) {
    int sock;
    struct sockaddr_in serverAddr;
    char buffer[1024];
    char message[2048];

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        handleError("Socket creation failed");
    }

    // Server address structure
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(SMTP_PORT);
    
    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, SMTP_SERVER, &serverAddr.sin_addr) <= 0) {
        handleError("Invalid address for SMTP server");
    }

    // Connect to SMTP server
    if (connect(sock, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        handleError("Connection to SMTP server failed");
    }

    // Read server response
    recv(sock, buffer, sizeof(buffer)-1, 0);
    printf("Response: %s\n", buffer);

    // Send HELO command
    sprintf(message, "HELO localhost\r\n");
    send(sock, message, strlen(message), 0);
    recv(sock, buffer, sizeof(buffer)-1, 0);
    printf("Response: %s\n", buffer);

    // Send MAIL FROM command
    sprintf(message, "MAIL FROM:<%s>\r\n", from);
    send(sock, message, strlen(message), 0);
    recv(sock, buffer, sizeof(buffer)-1, 0);
    printf("Response: %s\n", buffer);

    // Send RCPT TO command
    sprintf(message, "RCPT TO:<%s>\r\n", to);
    send(sock, message, strlen(message), 0);
    recv(sock, buffer, sizeof(buffer)-1, 0);
    printf("Response: %s\n", buffer);

    // Send DATA command
    send(sock, "DATA\r\n", 7, 0);
    recv(sock, buffer, sizeof(buffer)-1, 0);
    printf("Response: %s\n", buffer);

    // Prepare email content
    sprintf(message, "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
   
    // Send email content
    send(sock, message, strlen(message), 0);
    recv(sock, buffer, sizeof(buffer)-1, 0);
    printf("Response: %s\n", buffer);

    // Send QUIT command
    send(sock, "QUIT\r\n", 7, 0);
    recv(sock, buffer, sizeof(buffer)-1, 0);
    printf("Response: %s\n", buffer);

    // Close the socket
    close(sock);
    printf("Email sent successfully!\n");
}

void handleError(const char* errorMsg) {
    perror(errorMsg);
    exit(EXIT_FAILURE);
}