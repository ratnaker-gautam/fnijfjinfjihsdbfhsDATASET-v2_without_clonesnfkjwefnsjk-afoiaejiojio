//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024 

void send_email(const char *smtp_server, const char *from, const char *to, const char *subject, const char *body) {
    int sockfd;
    struct sockaddr_in server_addr;
    
    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    // Prepare the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    
    // Convert IP address to binary format
    if (inet_pton(AF_INET, smtp_server, &server_addr.sin_addr) <= 0) {
        perror("Invalid address / Address not supported");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    
    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    
    // Read server's response
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
    
    // Send HELO command
    snprintf(buffer, sizeof(buffer), "HELO localhost\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
    
    // Authenticating with AUTH LOGIN (for modern servers indicating basic auth)
    snprintf(buffer, sizeof(buffer), "AUTH LOGIN\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
    
    // Note: Replace the following Base64 encoding for your username and password
    snprintf(buffer, sizeof(buffer), "<Base64_encoded_username>\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    snprintf(buffer, sizeof(buffer), "<Base64_encoded_password>\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
    
    // Send MAIL FROM command
    snprintf(buffer, sizeof(buffer), "MAIL FROM: <%s>\r\n", from);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
    
    // Send RCPT TO command
    snprintf(buffer, sizeof(buffer), "RCPT TO: <%s>\r\n", to);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
    
    // Send DATA command
    snprintf(buffer, sizeof(buffer), "DATA\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
    
    // Send the email headers and body
    snprintf(buffer, sizeof(buffer), "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, from, to, body);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
    
    // Send QUIT command
    snprintf(buffer, sizeof(buffer), "QUIT\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
    
    // Clean up
    close(sockfd);
}

int main() {
    const char *smtp_server = "smtp.example.com"; // Your SMTP Server
    const char *from = "sender@example.com";      // Sender's email
    const char *to = "receiver@example.com";      // Receiver's email
    const char *subject = "Test Email from C SMTP Client"; // Email Subject
    const char *body = "Hello, this is a test email sent using a C program."; // Email Body

    send_email(smtp_server, from, to, subject, body);
    return 0;
}