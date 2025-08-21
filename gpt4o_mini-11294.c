//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define BUFFER_SIZE 1024
#define SMTP_PORT 25

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *command) {
    send(sockfd, command, strlen(command), 0);
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer)-1, 0);
    printf("%s", buffer);
}

int main() {
    int sockfd;
    struct sockaddr_in serv_addr;
    char *server="smtp.example.com"; // Change this to your SMTP server
    char *sender="your-email@example.com"; // Change this to your sender email
    char *recipient="recipient@example.com"; // Change this to your recipient email
    char *subject="Test Email from C SMTP Client";
    char *body="Hello, this is a test email sent from a C program using SMTP.";

    // Creating socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) 
        error("ERROR opening socket");

    // Setting up the server address struct
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, server, &serv_addr.sin_addr) <= 0) 
        error("ERROR invalid address");

    // Connecting to SMTP Server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) 
        error("ERROR connecting");

    // Receive the server greeting
    send_command(sockfd, "");

    // HELO command
    char helo_command[BUFFER_SIZE];
    snprintf(helo_command, sizeof(helo_command), "HELO %s\r\n", server);
    send_command(sockfd, helo_command);

    // MAIL FROM command
    char mail_from[BUFFER_SIZE];
    snprintf(mail_from, sizeof(mail_from), "MAIL FROM:<%s>\r\n", sender);
    send_command(sockfd, mail_from);

    // RCPT TO command
    char rcpt_to[BUFFER_SIZE];
    snprintf(rcpt_to, sizeof(rcpt_to), "RCPT TO:<%s>\r\n", recipient);
    send_command(sockfd, rcpt_to);

    // DATA command
    send_command(sockfd, "DATA\r\n");

    // Email header and body
    char email[BUFFER_SIZE];
    snprintf(email, sizeof(email), "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n.\r\n", sender, recipient, subject, body);
    send(sockfd, email, strlen(email), 0);
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer)-1, 0);
    printf("%s", buffer);

    // Quit command
    send_command(sockfd, "QUIT\r\n");

    // Closing the socket
    close(sockfd);
    return 0;
}