//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 25 // Standard SMTP port
#define MAX_BUFFER 1024

void send_email(const char *smtp_server, const char *from, const char *to, const char *subject, const char *body) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[MAX_BUFFER];
    char message[MAX_BUFFER * 2]; // Larger buffer for messages
    int response_code;

    // Creating a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed!");
        exit(1);
    }

    // Setting up server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(smtp_server);

    // Connecting to the SMTP server!
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to the SMTP server failed!");
        exit(1);
    }
    printf("🎉 Connected to SMTP server: %s\n", smtp_server);

    // Read the server's response
    recv(sock, buffer, MAX_BUFFER, 0);
    printf("%s", buffer);

    // HELO command
    sprintf(message, "HELO localhost\r\n");
    send(sock, message, strlen(message), 0);
    recv(sock, buffer, MAX_BUFFER, 0);
    printf("%s", buffer);

    // MAIL FROM
    sprintf(message, "MAIL FROM: <%s>\r\n", from);
    send(sock, message, strlen(message), 0);
    recv(sock, buffer, MAX_BUFFER, 0);
    printf("%s", buffer);

    // RCPT TO
    sprintf(message, "RCPT TO: <%s>\r\n", to);
    send(sock, message, strlen(message), 0);
    recv(sock, buffer, MAX_BUFFER, 0);
    printf("%s", buffer);

    // DATA command
    sprintf(message, "DATA\r\n");
    send(sock, message, strlen(message), 0);
    recv(sock, buffer, MAX_BUFFER, 0);
    printf("%s", buffer);

    // Sending email headers and body
    sprintf(message, "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send(sock, message, strlen(message), 0);
    recv(sock, buffer, MAX_BUFFER, 0);
    printf("%s", buffer);

    // QUIT command
    sprintf(message, "QUIT\r\n");
    send(sock, message, strlen(message), 0);
    recv(sock, buffer, MAX_BUFFER, 0);
    printf("%s", buffer);

    // Closing the socket
    close(sock);
    printf("🚀 Email sent successfully from <%s> to <%s>!\n", from, to);
}

int main() {
    // Example SMTP server and email details
    const char *smtp_server = "your.smtp.server";
    const char *from_email = "your_email@example.com";
    const char *to_email = "recipient@example.com";
    const char *subject = "Exciting Subject!";
    const char *body = "Hello there! This is a test email sent from a C email client! 🎉";

    // Sending the email
    send_email(smtp_server, from_email, to_email, subject, body);

    return 0;
}