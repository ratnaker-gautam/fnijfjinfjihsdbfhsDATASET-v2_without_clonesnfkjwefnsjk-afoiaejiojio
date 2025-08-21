//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_SERVER "smtp.example.com"  // Change to your SMTP server
#define SMTP_PORT 587                    // Common SMTP port
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *command) {
    send(sockfd, command, strlen(command), 0);
    
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    printf("%s", buffer);
}

void authenticate(int sockfd, const char *username, const char *password) {
    send_command(sockfd, "EHLO localhost\r\n");        // Introduce the client
    send_command(sockfd, "STARTTLS\r\n");               // Start TLS
    // Here TLS negotiation should occur. This is a placeholder.
    send_command(sockfd, "AUTH LOGIN\r\n");             // Begin authentication
    char encoded_username[BUFFER_SIZE], encoded_password[BUFFER_SIZE];

    // Base64 encode username and password
    sprintf(encoded_username, "base64-encoded-username");
    sprintf(encoded_password, "base64-encoded-password");
    
    // Sending username
    send_command(sockfd, strcat(encoded_username, "\r\n"));
    // Sending password
    send_command(sockfd, strcat(encoded_password, "\r\n"));
}

void send_email(int sockfd, const char *from, const char *to, const char *subject, const char *body) {
    send_command(sockfd, "MAIL FROM:<");
    send(sockfd, from, strlen(from), 0);
    send(sockfd, ">\r\n", 4, 0);
    
    send_command(sockfd, "RCPT TO:<");
    send(sockfd, to, strlen(to), 0);
    send(sockfd, ">\r\n", 4, 0);
    
    send_command(sockfd, "DATA\r\n");
    send(sockfd, subject, strlen(subject), 0);
    send(sockfd, "\r\n\r\n", 4, 0);  // Headers end
    send(sockfd, body, strlen(body), 0);
    send(sockfd, "\r\n.\r\n", 5, 0);  // End of data
    send_command(sockfd, "QUIT\r\n");
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("ERROR opening socket");
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Localhost for example

    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("ERROR connecting");
    }

    // Authenticate
    authenticate(sockfd, "username@example.com", "yourpassword");
    
    // Prepare email components
    const char *from = "sender@example.com";
    const char *to = "recipient@example.com";
    const char *subject = "Subject: Test Email\r\n";
    const char *body = "This is a test email sent from a simple SMTP client in C.";

    // Send email
    send_email(sockfd, from, to, subject, body);

    // Close the socket
    close(sockfd);
    return 0;
}