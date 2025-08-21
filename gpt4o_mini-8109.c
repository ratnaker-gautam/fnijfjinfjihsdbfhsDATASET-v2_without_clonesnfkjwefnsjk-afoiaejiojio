//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

typedef struct {
    char *smtp_server;
    char *username;
    char *password;
    char *from_email;
    char *to_email;
    char *subject;
    char *body;
} email_config;

void send_email(email_config *config) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, config->smtp_server, &server_addr.sin_addr);

    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to SMTP server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Read server response
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // HELO command
    sprintf(command, "HELO %s\r\n", config->from_email);
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Authenticate (basic - for demonstration purposes)
    sprintf(command, "AUTH LOGIN\r\n");
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Send username
    sprintf(command, "%s\r\n", config->username);
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Send password
    sprintf(command, "%s\r\n", config->password);
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Set the sender
    sprintf(command, "MAIL FROM:<%s>\r\n", config->from_email);
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Set the recipient
    sprintf(command, "RCPT TO:<%s>\r\n", config->to_email);
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Start the data section
    sprintf(command, "DATA\r\n");
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Email body
    sprintf(command, "Subject: %s\r\n\r\n%s\r\n.\r\n", config->subject, config->body);
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Quit the session
    sprintf(command, "QUIT\r\n");
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // Close socket
    close(sockfd);
}

int main() {
    email_config config;
    
    // Configurations - these can be set dynamically
    config.smtp_server = "smtp.example.com";
    config.username = "your_username_here";
    config.password = "your_password_here";
    config.from_email = "from@example.com";
    config.to_email = "to@example.com";
    config.subject = "Test Email";
    config.body = "This is a test email sent from a C program!";

    send_email(&config);

    return 0;
}