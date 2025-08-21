//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_SERVER "smtp.example.com" // Change this to your SMTP server
#define SMTP_PORT 587
#define BUFFER_SIZE 1024

// Function to send command and check response
int send_command(int sockfd, const char *cmd, const char *expected_code) {
    char buffer[BUFFER_SIZE];
    send(sockfd, cmd, strlen(cmd), 0);
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    buffer[BUFFER_SIZE - 1] = '\0'; // Null-terminate the string

    if (strstr(buffer, expected_code) == NULL) {
        fprintf(stderr, "Server response: %s", buffer);
        return 1; // Indicates a failure
    }
    return 0; // Success
}

// Function to send an email
void send_email(const char *from, const char *to, const char *subject, const char *body) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Creating socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Server address configuration
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // you may need to resolve this for real server

    // Connecting to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to the server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Read server response
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    buffer[BUFFER_SIZE - 1] = '\0';
    printf("Server: %s", buffer);

    // Sending HELO command
    if (send_command(sockfd, "HELO localhost\r\n", "250") != 0) {
        close(sockfd);
        return;
    }
    
    // Sending AUTH LOGIN command
    if (send_command(sockfd, "AUTH LOGIN\r\n", "334") != 0) {
        close(sockfd);
        return;
    }

    // Here you should encode your email and password in base64 
    // (This is just a placeholder; actual implementation of base64 encoding is required.)
    const char *encoded_email = "base64_encoded_email";
    const char *encoded_password = "base64_encoded_password";

    // Sending email
    if (send_command(sockfd, encoded_email, "334") != 0) {
        close(sockfd);
        return;
    }
    
    // Sending password
    if (send_command(sockfd, encoded_password, "235") != 0) {
        close(sockfd);
        return;
    }

    // Now we send the email data
    snprintf(buffer, sizeof(buffer),
             "MAIL FROM:<%s>\r\n", from);
    if (send_command(sockfd, buffer, "250") != 0) {
        close(sockfd);
        return;
    }
    
    snprintf(buffer, sizeof(buffer),
             "RCPT TO:<%s>\r\n", to);
    if (send_command(sockfd, buffer, "250") != 0) {
        close(sockfd);
        return;
    }

    // Specify that we are sending the data
    send_command(sockfd, "DATA\r\n", "354");
    
    // Sending email headers and body
    snprintf(buffer, sizeof(buffer),
             "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n.\r\n", from, to, subject, body);
    send(sockfd, buffer, strlen(buffer), 0);
    
    // Final command
    if (send_command(sockfd, buffer, "250") != 0) {
        close(sockfd);
        return;
    }

    // Send QUIT command to close the session
    send_command(sockfd, "QUIT\r\n", "221");
    
    // Close socket
    close(sockfd);
    printf("Email sent successfully!\n");
}

// Main function to test email sending
int main() {
    const char *from = "your_email@example.com"; // Change to your email
    const char *to = "recipient@example.com"; // Change to recipient's email
    const char *subject = "Hello from SMTP Client!";
    const char *body = "This is a test message.";

    send_email(from, to, subject, body);
    
    return 0;
}