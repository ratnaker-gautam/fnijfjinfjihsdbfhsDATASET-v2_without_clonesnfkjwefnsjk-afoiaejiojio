//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 25
#define SMTP_BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *command) {
    send(sockfd, command, strlen(command), 0);
    char buffer[SMTP_BUFFER_SIZE];
    recv(sockfd, buffer, SMTP_BUFFER_SIZE - 1, 0);
    printf("%s", buffer);
}

void send_email(const char *smtp_server, const char *from, const char *to, const char *subject, const char *body) {
    int sockfd;
    struct sockaddr_in server_address;

    // Creating socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Error opening socket");
    }

    // Setting up the server address structure
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SMTP_PORT);
    
    if (inet_pton(AF_INET, smtp_server, &server_address.sin_addr) <= 0) {
        error("Invalid address or address not supported");
    }

    // Connecting to the server
    if (connect(sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        error("Connection Failed");
    }

    // Receive server response
    char buffer[SMTP_BUFFER_SIZE];
    recv(sockfd, buffer, SMTP_BUFFER_SIZE - 1, 0);
    printf("Server: %s", buffer);

    // HELO command
    send_command(sockfd, "HELO localhost\r\n");

    // MAIL FROM command
    char mail_from_command[SMTP_BUFFER_SIZE];
    snprintf(mail_from_command, sizeof(mail_from_command), "MAIL FROM:<%s>\r\n", from);
    send_command(sockfd, mail_from_command);

    // RCPT TO command
    char rcpt_to_command[SMTP_BUFFER_SIZE];
    snprintf(rcpt_to_command, sizeof(rcpt_to_command), "RCPT TO:<%s>\r\n", to);
    send_command(sockfd, rcpt_to_command);

    // DATA command
    send_command(sockfd, "DATA\r\n");
    
    // Email data
    char email_message[SMTP_BUFFER_SIZE];
    snprintf(email_message, sizeof(email_message),
             "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n.\r\n", 
             from, to, subject, body);
    send(sockfd, email_message, strlen(email_message), 0);
    
    // Receive response after sending email
    recv(sockfd, buffer, SMTP_BUFFER_SIZE - 1, 0);
    printf("Server: %s", buffer);

    // QUIT command
    send_command(sockfd, "QUIT\r\n");

    // Close the socket
    close(sockfd);
}

int main() {
    const char *smtp_server = "smtp.example.com"; // Replace with your SMTP server
    const char *from = "sender@example.com";      // Sender email address
    const char *to = "recipient@example.com";      // Recipient email address
    const char *subject = "Test Email";            // Email subject
    const char *body = "This is a test email sent from a C SMTP Client!"; // Email body

    send_email(smtp_server, from, to, subject, body);

    return 0;
}