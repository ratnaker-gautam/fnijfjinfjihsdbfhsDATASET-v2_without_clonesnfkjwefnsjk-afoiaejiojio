//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void checkResponse(int sockfd, const char* expected_response) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));
    
    if (recv(sockfd, buffer, sizeof(buffer) - 1, 0) <= 0) {
        perror("Failed to receive response from server");
        exit(EXIT_FAILURE);
    }

    printf("Server response: %s", buffer);
    
    if (strncmp(buffer, expected_response, 3) != 0) {
        fprintf(stderr, "Unexpected response. Exiting for security reasons.\n");
        exit(EXIT_FAILURE);
    }
}

void sendCommand(int sockfd, const char* command) {
    printf("Sending command: %s", command);
    
    if (send(sockfd, command, strlen(command), 0) == -1) {
        perror("Failed to send command");
        exit(EXIT_FAILURE);
    }
}

void sendEmail(const char* smtp_server, const char* sender, const char* receiver, const char* subject, const char* body) {
    int sockfd;
    struct sockaddr_in server_addr;
    
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }
    
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    
    if (inet_pton(AF_INET, smtp_server, &server_addr.sin_addr) <= 0) {
        perror("Invalid SMTP server address");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to SMTP server failed");
        exit(EXIT_FAILURE);
    }

    checkResponse(sockfd, "220");

    sendCommand(sockfd, "HELO localhost\r\n");
    checkResponse(sockfd, "250");

    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "MAIL FROM:<%s>\r\n", sender);
    sendCommand(sockfd, command);
    checkResponse(sockfd, "250");
    
    snprintf(command, sizeof(command), "RCPT TO:<%s>\r\n", receiver);
    sendCommand(sockfd, command);
    checkResponse(sockfd, "250");

    sendCommand(sockfd, "DATA\r\n");
    checkResponse(sockfd, "354");

    snprintf(command, sizeof(command), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    sendCommand(sockfd, command);
    checkResponse(sockfd, "250");

    sendCommand(sockfd, "QUIT\r\n");
    checkResponse(sockfd, "221");

    close(sockfd);
}

int main() {
    const char* smtp_server = "smtp.example.com"; // Replace with your SMTP server
    const char* sender = "your_email@example.com"; // Replace with your email
    const char* receiver = "recipient@example.com"; // Replace with recipient email
    const char* subject = "Paranoid Email Test";
    const char* body = "This is a test email sent from a paranoid SMTP client.";

    printf("Initiating paranoid email sending process...\n");
    sendEmail(smtp_server, sender, receiver, subject, body);
    
    printf("Email sent successfully. Encrypted communication not implemented - proceed with caution.\n");
    return 0;
}