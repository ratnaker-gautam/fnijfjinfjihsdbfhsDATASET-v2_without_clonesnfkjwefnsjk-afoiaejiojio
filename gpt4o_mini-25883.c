//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

// Function to communicate with the SMTP server and send commands
int smtp_send_command(int sockfd, const char *command) {
    char buffer[BUFFER_SIZE];
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("%s", buffer);
    return 0;
}

// Function to establish a connection to the SMTP server
int smtp_connect(const char *server) {
    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(server);

    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to SMTP server failed");
        exit(EXIT_FAILURE);
    }

    // Receive welcome message
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("Connected to SMTP server: %s", buffer);
    
    return sockfd;
}

// Function to send an email
void smtp_send_email(int sockfd, const char *from, const char *to, const char *subject, const char *body) {
    char command[BUFFER_SIZE];

    // Sending HELO command
    sprintf(command, "HELO localhost\r\n");
    smtp_send_command(sockfd, command);

    // Sending MAIL FROM command
    sprintf(command, "MAIL FROM:<%s>\r\n", from);
    smtp_send_command(sockfd, command);

    // Sending RCPT TO command
    sprintf(command, "RCPT TO:<%s>\r\n", to);
    smtp_send_command(sockfd, command);

    // Sending DATA command
    sprintf(command, "DATA\r\n");
    smtp_send_command(sockfd, command);

    // Sending email headers and body
    sprintf(command, "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    smtp_send_command(sockfd, command);

    // Sending QUIT command
    sprintf(command, "QUIT\r\n");
    smtp_send_command(sockfd, command);
}

int main() {
    const char *smtp_server = "127.0.0.1"; // Set your SMTP server IP
    const char *from = "sender@example.com";
    const char *to = "receiver@example.com";
    const char *subject = "Curious SMTP Test";
    const char *body = "Hello! This is a sample email sent via a curious SMTP client in C.";

    int sockfd = smtp_connect(smtp_server);
    smtp_send_email(sockfd, from, to, subject, body);

    // Closing the socket
    close(sockfd);
    return 0;
}