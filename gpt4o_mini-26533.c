//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_LINE 1024
#define SERVER_PORT 587 // SMTP Port. Change to 465 for SSL.
#define SERVER "smtp.example.com" // Define your SMTP server

void send_email(int sockfd, const char *email) {
    send(sockfd, email, strlen(email), 0);
    char buffer[MAX_LINE];
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server Response: %s", buffer);
}

void build_email(char *email, const char *from, const char *to, const char *subject, const char *body) {
    sprintf(email, "EHLO localhost\r\n" // Hello command to the server
            "MAIL FROM:<%s>\r\n"       // Sender
            "RCPT TO:<%s>\r\n"         // Recipient
            "DATA\r\n"                  // Start of the data
            "Subject: %s\r\n\r\n"      // Subject line with header
            "%s\r\n.\r\n"              // Body of the email
            "QUIT\r\n",                 // Terminate session
            from, to, subject, body);
}

int main() {
    char email[MAX_LINE];
    char *from = "your_email@example.com";   // Sender's email
    char *to = "recipient@example.com";       // Recipient's email
    char *subject = "Hello from C Email Client!";
    char *body = "This is a test email sent from a C email client.";
    
    struct sockaddr_in server_addr;
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    
    if (sockfd < 0) {
        perror("Socket creation failed");
        return EXIT_FAILURE;
    }
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);
    
    // Connecting to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to the server failed");
        close(sockfd);
        return EXIT_FAILURE;
    }
    
    // First, receive the server's greeting.
    char buffer[MAX_LINE];
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server Response: %s", buffer);

    // Send Email
    build_email(email, from, to, subject, body);
    send_email(sockfd, email);

    // Clean up and exit.
    close(sockfd);
    return EXIT_SUCCESS;
}