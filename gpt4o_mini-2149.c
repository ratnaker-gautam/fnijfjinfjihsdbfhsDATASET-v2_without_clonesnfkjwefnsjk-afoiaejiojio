//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void send_command(int sockfd, const char *command) {
    char buffer[BUFFER_SIZE];
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);
}

void smtp_send_mail(const char *from, const char *to, const char *subject, const char *body) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setup the SMTP server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace with your SMTP server IP

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer); // Receive welcome message

    send_command(sockfd, "EHLO localhost\r\n");
    send_command(sockfd, "AUTH LOGIN\r\n");

    // Base64 encode your credentials
    const char *username = "your_username"; // Replace with your username
    const char *password = "your_password"; // Replace with your password
    char encoded_username[BUFFER_SIZE];
    char encoded_password[BUFFER_SIZE];

    sprintf(encoded_username, "dXNlcm5hbWU="); // Base64((username))
    sprintf(encoded_password, "cGFzc3dvcmQ="); // Base64((password))
    
    send_command(sockfd, encoded_username);
    send_command(sockfd, encoded_password);

    send_command(sockfd, "MAIL FROM:<");
    send(sockfd, from, strlen(from), 0);
    send(sockfd, ">\r\n", 4, 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);

    send_command(sockfd, "RCPT TO:<");
    send(sockfd, to, strlen(to), 0);
    send(sockfd, ">\r\n", 4, 0);
    printf("%s", buffer);

    send_command(sockfd, "DATA\r\n");
    
    // Prepare the email content
    snprintf(buffer, BUFFER_SIZE,
             "Subject: %s\r\n"
             "From: %s\r\n"
             "To: %s\r\n"
             "\r\n"
             "%s\r\n"
             ".\r\n", subject, from, to, body);
    
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("%s", buffer);

    send_command(sockfd, "QUIT\r\n");

    close(sockfd);
}

int main() {
    const char *from = "sender@example.com"; // Sender's email
    const char *to = "recipient@example.com"; // Recipient's email
    const char *subject = "Test Email from C SMTP Client";
    const char *body = "Hello, this is a test email sent from a C SMTP Client.";

    smtp_send_mail(from, to, subject, body);
    
    return 0;
}