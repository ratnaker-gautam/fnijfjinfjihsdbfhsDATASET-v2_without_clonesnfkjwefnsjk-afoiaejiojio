//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 25
#define MAX_BUF 1024
#define SERVER_ADDRESS "smtp.example.com"
#define EMAIL "your_email@example.com"
#define PASSWORD "your_password"

void send_command(int sockfd, const char *cmd) {
    send(sockfd, cmd, strlen(cmd), 0);
    char response[MAX_BUF];
    recv(sockfd, response, sizeof(response) - 1, 0);
    printf("Response: %s\n", response);
}

void smtp_send_email(const char *to, const char *subject, const char *body) {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, SERVER_ADDRESS, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    send_command(sockfd, "HELO localhost\r\n");
    
    // Authenticate logic should be added here

    char command[MAX_BUF];
    snprintf(command, sizeof(command), "MAIL FROM:<%s>\r\n", EMAIL);
    send_command(sockfd, command);

    snprintf(command, sizeof(command), "RCPT TO:<%s>\r\n", to);
    send_command(sockfd, command);

    send_command(sockfd, "DATA\r\n");

    snprintf(command, sizeof(command), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send(sockfd, command, strlen(command), 0);
    printf("Email sent.\n");

    send_command(sockfd, "QUIT\r\n");
    close(sockfd);
}

int main() {
    const char *to = "recipient@example.com";
    const char *subject = "Test Email from C Client";
    const char *body = "Hello, this is a test email sent from a C email client!";
    
    smtp_send_email(to, subject, body);

    return 0;
}