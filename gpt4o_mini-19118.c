//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <ctype.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void error_exit(const char* msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char* cmd) {
    send(sockfd, cmd, strlen(cmd), 0);
    char buffer[BUFFER_SIZE];
    
    // Receive response from server
    if (recv(sockfd, buffer, sizeof(buffer) - 1, 0) < 0) {
        error_exit("Error receiving from server");
    }
    
    printf("Server: %s", buffer);
}

void smtp_auth(int sockfd, const char* username, const char* password) {
    // Base64 encode username and password for authentication (simplified example)
    char auth_cmd[BUFFER_SIZE];
    snprintf(auth_cmd, sizeof(auth_cmd), "AUTH LOGIN\r\n");
    send_command(sockfd, auth_cmd);

    // Send Username
    send(sockfd, username, strlen(username), 0);
    send(sockfd, "\r\n", 2, 0);
    recv(sockfd, auth_cmd, sizeof(auth_cmd) - 1, 0);
    printf("Server: %s", auth_cmd);

    // Send Password
    send(sockfd, password, strlen(password), 0);
    send(sockfd, "\r\n", 2, 0);
    recv(sockfd, auth_cmd, sizeof(auth_cmd) - 1, 0);
    printf("Server: %s", auth_cmd);
}

void send_email(int sockfd, const char* from, const char* to, const char* subject, const char* message) {
    char cmd[BUFFER_SIZE];

    // Send MAIL FROM command
    snprintf(cmd, sizeof(cmd), "MAIL FROM: <%s>\r\n", from);
    send_command(sockfd, cmd);

    // Send RCPT TO command
    snprintf(cmd, sizeof(cmd), "RCPT TO: <%s>\r\n", to);
    send_command(sockfd, cmd);

    // Send DATA command
    send_command(sockfd, "DATA\r\n");

    // Create the email content
    snprintf(cmd, sizeof(cmd), "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, from, to, message);
    send(sockfd, cmd, strlen(cmd), 0);
    recv(sockfd, cmd, sizeof(cmd) - 1, 0);
    printf("Server: %s", cmd);
}

int main() {
    const char* smtp_server = "smtp.example.com"; // Change to your SMTP server
    const char* username = "your_username"; // Change to your SMTP username
    const char* password = "your_password"; // Change to your SMTP password
    const char* from = "you@example.com"; // Change to your email
    const char* to = "recipient@example.com"; // Change to recipient email
    const char* subject = "Test Email from SMTP Client";
    const char* message = "Hello, this is a test email sent from my SMTP client program!";

    // Creating socket file descriptor
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error_exit("Unable to create socket");
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    
    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, smtp_server, &server_addr.sin_addr) <= 0) {
        error_exit("Invalid address / Address not supported");
    }

    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        error_exit("Connection failed");
    }

    // Initial greeting from server
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("Server: %s", buffer);

    // Authenticate to server
    smtp_auth(sockfd, username, password);

    // Send email
    send_email(sockfd, from, to, subject, message);

    // Close the connection
    send_command(sockfd, "QUIT\r\n");
    close(sockfd);

    return 0;
}