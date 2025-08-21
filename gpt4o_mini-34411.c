//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER "smtp.example.com" // Replace with your SMTP server
#define PORT 25                     // Change to 587 for TLS/STARTTLS
#define BUFFER_SIZE 1024

void send_email(int sockfd, const char *from, const char *to, const char *subject, const char *message) {
    char buffer[BUFFER_SIZE];

    // HELO command
    sprintf(buffer, "HELO localhost\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // MAIL FROM command
    sprintf(buffer, "MAIL FROM:<%s>\r\n", from);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // RCPT TO command
    sprintf(buffer, "RCPT TO:<%s>\r\n", to);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // DATA command
    sprintf(buffer, "DATA\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Email headers and body
    sprintf(buffer, "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, from, to, message);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // QUIT command
    sprintf(buffer, "QUIT\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    // Replace with actual sender and receiver email addresses
    const char *from = "sender@example.com";
    const char *to = "recipient@example.com";
    const char *subject = "Test Email";
    const char *message = "Hello, this is a test email sent from a C program.";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return EXIT_FAILURE;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("192.0.2.0"); // Replace with correct server IP

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(sockfd);
        return EXIT_FAILURE;
    }

    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    send_email(sockfd, from, to, subject, message);

    close(sockfd);
    return EXIT_SUCCESS;
}