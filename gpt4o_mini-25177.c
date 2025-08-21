//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER_PORT 587
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_email(int sockfd, const char *mail_from, const char *rcpt_to, const char *subject, const char *body) {
    char buffer[BUFFER_SIZE];

    // Begin communication
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) error("recv failed");
    printf("%s", buffer);
    
    // HELO
    send(sockfd, "HELO localhost\r\n", 17, 0);
    recv(sockfd, buffer, sizeof(buffer), 0);

    // MAIL FROM
    snprintf(buffer, sizeof(buffer), "MAIL FROM:<%s>\r\n", mail_from);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);

    // RCPT TO
    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", rcpt_to);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);

    // DATA
    send(sockfd, "DATA\r\n", 7, 0);
    recv(sockfd, buffer, sizeof(buffer), 0);

    // Email headers and body
    snprintf(buffer, sizeof(buffer), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    
    // QUIT
    send(sockfd, "QUIT\r\n", 7, 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    const char *server_ip = "127.0.0.1"; // Replace with your SMTP server IP
    const char *mail_from = "sender@example.com"; // Replace with sender email
    const char *rcpt_to = "recipient@example.com"; // Replace with recipient email
    const char *subject = "Test Email from C Client";
    const char *body = "Hello, this is a test email sent from a C email client!";

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) 
        error("Could not create socket");

    // Set up server address struct
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    
    // Convert IPv4 address from text to binary form
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) 
        error("Invalid address or Address not supported");

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) 
        error("Connection Failed");

    // Send mail
    send_email(sockfd, mail_from, rcpt_to, subject, body);

    // Close socket
    close(sockfd);
    
    printf("Email sent successfully!\n");
    return 0;
}