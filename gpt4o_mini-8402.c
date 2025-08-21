//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 587
#define BUFFER_SIZE 1024

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *command) {
    send(sockfd, command, strlen(command), 0);
}

void receive_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("Server Response: %s", buffer);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char email_from[100];
    char email_to[100];
    char subject[100];
    char body[500];
    char message[1024];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        handle_error("Failed to create socket");
    }

    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    
    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, "smtp.example.com", &server_addr.sin_addr) <= 0) {
        handle_error("Invalid address / Address not supported");
    }

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handle_error("Connection failed");
    }

    // Receive server response
    receive_response(sockfd);

    // SMTP AUTH LOGIN
    send_command(sockfd, "EHLO localhost\r\n");
    receive_response(sockfd);

    // Input from user
    printf("Enter sender email: ");
    fgets(email_from, sizeof(email_from), stdin);
    email_from[strcspn(email_from, "\n")] = 0; // Remove newline

    printf("Enter recipient email: ");
    fgets(email_to, sizeof(email_to), stdin);
    email_to[strcspn(email_to, "\n")] = 0; // Remove newline

    printf("Enter email subject: ");
    fgets(subject, sizeof(subject), stdin);
    subject[strcspn(subject, "\n")] = 0; // Remove newline

    printf("Enter email body:\n");
    fgets(body, sizeof(body), stdin);
    body[strcspn(body, "\n")] = 0; // Remove newline

    // Send MAIL FROM command
    snprintf(message, sizeof(message), "MAIL FROM:<%s>\r\n", email_from);
    send_command(sockfd, message);
    receive_response(sockfd);

    // Send RCPT TO command
    snprintf(message, sizeof(message), "RCPT TO:<%s>\r\n", email_to);
    send_command(sockfd, message);
    receive_response(sockfd);

    // Send DATA command
    send_command(sockfd, "DATA\r\n");
    receive_response(sockfd);

    // Compose the email
    snprintf(message, sizeof(message),
             "Subject: %s\r\n"
             "From: %s\r\n"
             "To: %s\r\n"
             "\r\n"
             "%s\r\n"
             ".\r\n",
             subject, email_from, email_to, body);

    // Send the email
    send(sockfd, message, strlen(message), 0);
    receive_response(sockfd);

    // Send QUIT command
    send_command(sockfd, "QUIT\r\n");
    receive_response(sockfd);

    // Close the socket
    close(sockfd);

    printf("Email sent successfully!\n");

    return 0;
}