//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER_PORT 25
#define MAX_BUFFER 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void smtp_greet(int sockfd) {
    char buffer[MAX_BUFFER];
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);
}

void smtp_send(int sockfd, const char *msg) {
    send(sockfd, msg, strlen(msg), 0);
    char buffer[MAX_BUFFER];
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    const char *smtp_server = "smtp.example.com"; // Replace with an actual SMTP server
    const char *from_email = "your_email@example.com"; // Replace with your actual email
    const char *to_email = "recipient_email@example.com"; // Replace with recipient's actual email
    const char *subject = "Test Email";
    const char *body = "Hello, this is a test email sent from a C SMTP client.";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error("ERROR opening socket");

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    
    // Convert the address from text to binary form
    if(inet_pton(AF_INET, smtp_server, &server_addr.sin_addr) <= 0) {
        error("INVALID ADDRESS/ADDRESS NOT SUPPORTED");
    }

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        error("ERROR connecting");
    }

    smtp_greet(sockfd);

    smtp_send(sockfd, "EHLO localhost\r\n"); // Sending EHLO command to the server

    char mail_command[MAX_BUFFER];
    sprintf(mail_command, "MAIL FROM:<%s>\r\n", from_email);
    smtp_send(sockfd, mail_command);

    sprintf(mail_command, "RCPT TO:<%s>\r\n", to_email);
    smtp_send(sockfd, mail_command);

    smtp_send(sockfd, "DATA\r\n");

    char data_command[MAX_BUFFER];
    sprintf(data_command, "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    smtp_send(sockfd, data_command);

    smtp_send(sockfd, "QUIT\r\n");

    close(sockfd);
    return 0;
}