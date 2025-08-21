//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *cmd) {
    if (send(sockfd, cmd, strlen(cmd), 0) < 0) {
        die("send");
    }
}

void receive_response(int sockfd, char *buffer, size_t buffer_size) {
    memset(buffer, 0, buffer_size);
    int bytes_received = recv(sockfd, buffer, buffer_size - 1, 0);
    if (bytes_received < 0) {
        die("recv");
    }
    printf("Server: %s", buffer);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    
    const char *smtp_server = "smtp.example.com"; // Change to your SMTP server
    const char *from_email = "sender@example.com"; // Change to the sender email
    const char *to_email = "recipient@example.com"; // Change to the recipient email
    const char *subject = "Test Email";
    const char *body = "Hello, this is a test email from my SMTP client!";
    
    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        die("socket");
    }
    
    // Initialize server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    
    // Resolve SMTP server address
    if (inet_pton(AF_INET, smtp_server, &server_addr.sin_addr) <= 0) {
        die("inet_pton");
    }
    
    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        die("connect");
    }
    
    // Receive server greeting
    receive_response(sockfd, buffer, BUFFER_SIZE);
    
    // Send HELO command
    send_command(sockfd, "HELO localhost\r\n");
    receive_response(sockfd, buffer, BUFFER_SIZE);
    
    // Send MAIL FROM command
    char mail_from[BUFFER_SIZE];
    snprintf(mail_from, sizeof(mail_from), "MAIL FROM:<%s>\r\n", from_email);
    send_command(sockfd, mail_from);
    receive_response(sockfd, buffer, BUFFER_SIZE);
    
    // Send RCPT TO command
    char rcpt_to[BUFFER_SIZE];
    snprintf(rcpt_to, sizeof(rcpt_to), "RCPT TO:<%s>\r\n", to_email);
    send_command(sockfd, rcpt_to);
    receive_response(sockfd, buffer, BUFFER_SIZE);
    
    // Send DATA command
    send_command(sockfd, "DATA\r\n");
    receive_response(sockfd, buffer, BUFFER_SIZE);
    
    // Prepare the email headers and body
    char email[BUFFER_SIZE];
    snprintf(email, sizeof(email),
             "Subject: %s\r\n"
             "From: %s\r\n"
             "To: %s\r\n"
             "\r\n"
             "%s\r\n"
             ".\r\n",
             subject, from_email, to_email, body);

    // Send email content
    send_command(sockfd, email);
    receive_response(sockfd, buffer, BUFFER_SIZE);
    
    // Send QUIT command
    send_command(sockfd, "QUIT\r\n");
    receive_response(sockfd, buffer, BUFFER_SIZE);

    // Clean up and close socket
    close(sockfd);
    printf("Email sent successfully!\n");

    return 0;
}