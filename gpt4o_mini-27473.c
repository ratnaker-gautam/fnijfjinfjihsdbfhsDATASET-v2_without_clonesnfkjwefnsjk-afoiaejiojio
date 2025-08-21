//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_command(int sockfd, const char *cmd, char *response) {
    send(sockfd, cmd, strlen(cmd), 0);
    recv(sockfd, response, BUFFER_SIZE - 1, 0);
    printf("Server: %s\n", response);
}

void build_email(char *email, const char *from, const char *to, const char *subject, const char *body) {
    sprintf(email, "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s", from, to, subject, body);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    const char *smtp_server = "smtp.gmail.com"; // Example SMTP server
    const char *from_email = "your_email@gmail.com"; // Your email
    const char *to_email = "recipient_email@example.com"; // Recipient email
    const char *subject = "Test Email";
    const char *body = "This is a test email sent from a C SMTP client.";

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Error opening socket");
    }

    // Set up the server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, smtp_server, &server_addr.sin_addr);

    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Error connecting to the server");
    }

    // Receive server greeting
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    printf("Server: %s\n", buffer);

    // HELO command
    send_command(sockfd, "HELO localhost\r\n", buffer);

    // AUTH LOGIN (this is a simplified version, normally you would base64 encode the username and password)
    send_command(sockfd, "AUTH LOGIN\r\n", buffer);
    send_command(sockfd, "your_base64_encoded_username\r\n", buffer);
    send_command(sockfd, "your_base64_encoded_password\r\n", buffer);

    // MAIL FROM command
    char mail_from_cmd[BUFFER_SIZE];
    sprintf(mail_from_cmd, "MAIL FROM: <%s>\r\n", from_email);
    send_command(sockfd, mail_from_cmd, buffer);

    // RCPT TO command
    char rcpt_to_cmd[BUFFER_SIZE];
    sprintf(rcpt_to_cmd, "RCPT TO: <%s>\r\n", to_email);
    send_command(sockfd, rcpt_to_cmd, buffer);

    // DATA command
    send_command(sockfd, "DATA\r\n", buffer);

    // Build the email
    char email[BUFFER_SIZE];
    build_email(email, from_email, to_email, subject, body);
    
    // Send the email content
    strcat(email, "\r\n.\r\n"); // End of data
    send(sockfd, email, strlen(email), 0);
    
    // Receive the response
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    printf("Server: %s\n", buffer);

    // QUIT command
    send_command(sockfd, "QUIT\r\n", buffer);

    // Closing the socket
    close(sockfd);

    return 0;
}