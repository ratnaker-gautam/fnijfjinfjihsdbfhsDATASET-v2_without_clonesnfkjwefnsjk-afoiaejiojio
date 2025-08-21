//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAXLINE 1024
#define SMTP_PORT 587  // Default SMTP port for TLS
#define SERVER "smtp.example.com" // Replace with your SMTP server
#define USERNAME "your_email@example.com" // SMTP username
#define PASSWORD "your_password" // SMTP password

// Function for sending strings to the SMTP server
void send_command(int sockfd, const char *cmd, const char *expected_response) {
    char buffer[MAXLINE];
    // Send the command to the server
    write(sockfd, cmd, strlen(cmd));
    // Read the server's response
    read(sockfd, buffer, sizeof(buffer));
    printf("SMTP Server: %s", buffer);
    // Simple check for expected response
    if (strncmp(buffer, expected_response, 3) != 0) {
        fprintf(stderr, "Error: Unexpected response from server!\n");
        exit(EXIT_FAILURE);
    }
}

// Let's qualify this program with some ground rules for SMTP communication!
void smtp_client() {
    int sockfd;
    struct sockaddr_in server_addr;
    
    // Establishing the connection
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Specifying server details
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("192.0.2.1"); // Replace with SMTP server IP or hostname

    // Connecting to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Greeting from the server
    send_command(sockfd, "HELO localhost\r\n", "250");

    // Authenticating with the server
    send_command(sockfd, "AUTH LOGIN\r\n", "334");
    char encoded_username[MAXLINE]; // Placeholder for encoded input
    char encoded_password[MAXLINE]; // Placeholder for encoded password
    // Encode credentials in base64 - not implemented here!
    
    // Sending username
    send_command(sockfd, strcat(encoded_username, "\r\n"), "334");
    // Sending password
    send_command(sockfd, strcat(encoded_password, "\r\n"), "235");

    // Starting the mail transaction
    send_command(sockfd, "MAIL FROM:<your_email@example.com>\r\n", "250");
    send_command(sockfd, "RCPT TO:<recipient@example.com>\r\n", "250");

    // Data command
    send_command(sockfd, "DATA\r\n", "354");

    // Email content 
    const char *message = "Subject: Test Email\r\n"
                          "From: your_email@example.com\r\n"
                          "To: recipient@example.com\r\n"
                          "\r\n"
                          "This is a test email sent from a simple SMTP client in C.\r\n"
                          ".\r\n"; // The period on a line by itself signals the end of the message
    write(sockfd, message, strlen(message));
    
    // Receive confirmation
    char buffer[MAXLINE];
    read(sockfd, buffer, sizeof(buffer));
    printf("SMTP Server: %s", buffer);
    if (strncmp(buffer, "250", 3) != 0) {
        fprintf(stderr, "Error: The email was not accepted!\n");
    }

    // Closing the connection
    send_command(sockfd, "QUIT\r\n", "221");
    close(sockfd);
}

// The main function driving the SMTP client
int main() {
    smtp_client();
    return 0;
}