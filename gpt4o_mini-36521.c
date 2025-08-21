//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_PORT 587
#define BUFFER_SIZE 1024

void send_command(int sockfd, const char *cmd, const char *response_prefix) {
    char buffer[BUFFER_SIZE];
    
    send(sockfd, cmd, strlen(cmd), 0);
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    buffer[BUFFER_SIZE - 1] = '\0'; // Null terminate buffer

    if (strncmp(buffer, response_prefix, strlen(response_prefix)) != 0) {
        fprintf(stderr, "Error: Unexpected response: %s", buffer);
        exit(EXIT_FAILURE);
    }
}

void smtp_send(const char *smtp_server, const char *from_email, const char *to_email, const char *subject, const char *body) {
    // Create a socket
    int sockfd;
    struct sockaddr_in server_addr;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(smtp_server);

    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to the server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Read the server's welcome message
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    buffer[BUFFER_SIZE - 1] = '\0'; // Null terminate buffer
    printf("Server: %s", buffer);

    // Start communicating with the server
    send_command(sockfd, "EHLO localhost\r\n", "250");
    send_command(sockfd, "STARTTLS\r\n", "220");
    send_command(sockfd, "AUTH LOGIN\r\n", "334");

    // Mock user credentials (base64 encode them in a real implementation)
    const char *username = "your_email@gmail.com"; // Change to actual user email
    const char *password = "your_password"; // Change to actual password

    char auth_cmd[BUFFER_SIZE];
    snprintf(auth_cmd, sizeof(auth_cmd), "%s\r\n", username);
    send_command(sockfd, auth_cmd, "334");
    
    snprintf(auth_cmd, sizeof(auth_cmd), "%s\r\n", password);
    send_command(sockfd, auth_cmd, "235");

    // Now we can send the email
    snprintf(auth_cmd, sizeof(auth_cmd), "MAIL FROM:<%s>\r\n", from_email);
    send_command(sockfd, auth_cmd, "250");
    
    snprintf(auth_cmd, sizeof(auth_cmd), "RCPT TO:<%s>\r\n", to_email);
    send_command(sockfd, auth_cmd, "250");
    
    send_command(sockfd, "DATA\r\n", "354");
    
    // Prepare email data
    char message[BUFFER_SIZE * 2];
    snprintf(message, sizeof(message),
             "From: %s\r\n"
             "To: %s\r\n"
             "Subject: %s\r\n"
             "\r\n"
             "%s\r\n"
             ".\r\n", from_email, to_email, subject, body);
    
    send(sockfd, message, strlen(message), 0);
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    buffer[BUFFER_SIZE - 1] = '\0'; // Null terminate buffer
    printf("Server: %s", buffer);
    
    // Ending the session
    send_command(sockfd, "QUIT\r\n", "221");

    // Close the socket
    close(sockfd);
    printf("Email sent successfully! 📨\n");
}

int main() {
    printf("Welcome to the SMTP Client! 🌐\n");

    const char *smtp_server = "smtp.gmail.com"; // Example SMTP server
    const char *from_email = "your_email@gmail.com"; // Your email
    const char *to_email = "recipient@example.com"; // Recipient's email
    const char *subject = "Hello from SMTP Client";
    const char *body = "This is a test email sent from a custom SMTP client written in C!";

    smtp_send(smtp_server, from_email, to_email, subject, body);

    return 0;
}