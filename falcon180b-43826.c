//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define SERVER "smtp.gmail.com"
#define PORT 587
#define USERNAME "your_email@gmail.com"
#define PASSWORD "your_password"
#define FROM "your_email@gmail.com"
#define TO "recipient_email@gmail.com"
#define SUBJECT "Test Email"
#define BODY "This is a test email sent using SMTP client."
#define BUFFER_SIZE 1024

// Function to send email
void send_email(int sock) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    // Send HELO command
    sprintf(buffer, "HELO %s\r\n", SERVER);
    send(sock, buffer, strlen(buffer), 0);

    // Send AUTH LOGIN command
    sprintf(buffer, "AUTH LOGIN\r\n");
    send(sock, buffer, strlen(buffer), 0);

    // Send username
    sprintf(buffer, "%s\r\n", USERNAME);
    send(sock, buffer, strlen(buffer), 0);

    // Send password
    sprintf(buffer, "%s\r\n", PASSWORD);
    send(sock, buffer, strlen(buffer), 0);

    // Send MAIL FROM command
    sprintf(buffer, "MAIL FROM:<%s>\r\n", FROM);
    send(sock, buffer, strlen(buffer), 0);

    // Send RCPT TO command
    sprintf(buffer, "RCPT TO:<%s>\r\n", TO);
    send(sock, buffer, strlen(buffer), 0);

    // Send DATA command
    sprintf(buffer, "DATA\r\n");
    send(sock, buffer, strlen(buffer), 0);

    // Send email body
    sprintf(buffer, "Subject: %s\r\n\r\n%s\r\n.\r\n", SUBJECT, BODY);
    send(sock, buffer, strlen(buffer), 0);

    // Close connection
    close(sock);
}

int main() {
    int sock;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    // Connect to server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        return 1;
    }

    // Send email
    send_email(sock);

    return 0;
}