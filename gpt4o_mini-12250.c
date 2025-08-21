//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 587
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_email(int sockfd, const char *from, const char *to, const char *subject, const char *body) {
    char buffer[BUFFER_SIZE];

    snprintf(buffer, sizeof(buffer), "MAIL FROM:<%s>\r\n", from);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
    
    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", to);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    send(sockfd, "DATA\r\n", 6, 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    snprintf(buffer, sizeof(buffer), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error("ERROR opening socket");

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "your.smtp.server", &server_addr.sin_addr); // Replace with your SMTP server IP

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("ERROR connecting");
    }

    // Reading server response
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    send(sockfd, "EHLO localhost\r\n", 17, 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    // Authentication can be added here if required

    char *from = "your_email@example.com"; // Replace with sender's email
    char *to = "recipient@example.com"; // Replace with recipient's email
    char *subject = "Hello from C Email Client";
    char *body = "This is a test email sent from a C program.";

    send_email(sockfd, from, to, subject, body);

    send(sockfd, "QUIT\r\n", 6, 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    close(sockfd);
    return 0;
}