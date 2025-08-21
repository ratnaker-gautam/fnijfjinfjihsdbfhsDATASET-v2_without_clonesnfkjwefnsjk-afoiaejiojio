//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_PORT 25
#define BUFFER_SIZE 1024

void handle_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    buffer[sizeof(buffer) - 1] = '\0';
    printf("Server: %s", buffer);
}

void send_command(int sockfd, const char *command) {
    printf("Client: %s", command);
    send(sockfd, command, strlen(command), 0);
    handle_response(sockfd);
}

int main() {
    char *smtp_server = "smtp.example.com"; 
    char *from = "you@example.com";
    char *to = "friend@example.com";
    char *subject = "Hello from Our Cheerful SMTP Client!";
    char *body = "Hey there! 🌟\nJust wanted to share some positive vibes and see if this SMTP client works well! 😊\nCheers!";
    
    struct sockaddr_in server_address;
    int sockfd;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed!");
        exit(EXIT_FAILURE);
    }

    // Define server properties
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, smtp_server, &server_address.sin_addr);

    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Connection to the SMTP server failed!");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("🎉 Connected to SMTP server: %s\n", smtp_server);
    
    // Initial greeting
    handle_response(sockfd);
    
    // HELO command
    char helo_command[BUFFER_SIZE];
    snprintf(helo_command, sizeof(helo_command), "HELO localhost\r\n");
    send_command(sockfd, helo_command);

    // MAIL FROM command
    char mail_from[BUFFER_SIZE];
    snprintf(mail_from, sizeof(mail_from), "MAIL FROM:<%s>\r\n", from);
    send_command(sockfd, mail_from);

    // RCPT TO command
    char rcpt_to[BUFFER_SIZE];
    snprintf(rcpt_to, sizeof(rcpt_to), "RCPT TO:<%s>\r\n", to);
    send_command(sockfd, rcpt_to);

    // DATA command
    send_command(sockfd, "DATA\r\n");

    // Email Content
    char email_content[BUFFER_SIZE];
    snprintf(email_content, sizeof(email_content), "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n.\r\n", from, to, subject, body);
    send(sockfd, email_content, strlen(email_content), 0);
    handle_response(sockfd);

    // QUIT command
    send_command(sockfd, "QUIT\r\n");

    // Close socket
    close(sockfd);
    printf("🎊 Email sent successfully! Goodbye! 👋\n");

    return 0;
}