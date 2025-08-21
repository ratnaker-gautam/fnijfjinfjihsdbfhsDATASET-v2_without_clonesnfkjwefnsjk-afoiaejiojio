//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <errno.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void error(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

int smtp_send_command(int sockfd, const char *cmd) {
    send(sockfd, cmd, strlen(cmd), 0);
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    printf("Server: %s", buffer);
    return atoi(buffer);
}

void smtp_send_email(const char *smtp_server, const char *username, const char *password,
                     const char *from_email, const char *to_email, const char *subject, const char *body) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        error("Socket creation failed");
    }
    
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SMTP_PORT);

    if (inet_pton(AF_INET, smtp_server, &server_address.sin_addr) <= 0) {
        close(sockfd);
        error("Invalid address or Address not supported");
    }

    if (connect(sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        close(sockfd);
        error("Connection to SMTP server failed");
    }
    
    smtp_send_command(sockfd, "HELO localhost\r\n");
    smtp_send_command(sockfd, "AUTH LOGIN\r\n");
    char auth[BUFFER_SIZE];
    
    // Base64 Encode the username and password
    sprintf(auth, "%s\r\n", username);
    smtp_send_command(sockfd, auth);
    
    sprintf(auth, "%s\r\n", password);
    smtp_send_command(sockfd, auth);
    
    sprintf(auth, "MAIL FROM:<%s>\r\n", from_email);
    smtp_send_command(sockfd, auth);
    
    sprintf(auth, "RCPT TO:<%s>\r\n", to_email);
    smtp_send_command(sockfd, auth);
    
    smtp_send_command(sockfd, "DATA\r\n");
    
    char mail_data[BUFFER_SIZE];
    snprintf(mail_data, sizeof(mail_data), "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, from_email, to_email, body);
    send(sockfd, mail_data, strlen(mail_data), 0);
    
    smtp_send_command(sockfd, "QUIT\r\n");
    
    close(sockfd);
}

int main() {
    const char *smtp_server = "smtp.example.com"; // Replace with your SMTP server
    const char *username = "your_username";        // Replace with your username
    const char *password = "your_password";        // Replace with your password
    const char *from_email = "from@example.com";   // Replace with sender's email
    const char *to_email = "to@example.com";       // Replace with receiver's email
    const char *subject = "Test Email from C SMTP Client";
    const char *body = "Hello, this is a test email sent from my C program!";

    smtp_send_email(smtp_server, username, password, from_email, to_email, subject, body);
    printf("Email sent successfully!\n");

    return 0;
}