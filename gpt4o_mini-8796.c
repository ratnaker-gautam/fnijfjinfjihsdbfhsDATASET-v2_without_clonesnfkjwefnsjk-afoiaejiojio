//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 587 // Use of standard SMTP port
#define SERVER "smtp.example.com" // Set your SMTP server here
#define BUFFER_SIZE 1024

// Function to handle communication with the server
void communicate_with_server(int sockfd) {
    char buffer[BUFFER_SIZE];

    // Reading server response
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Sending HELO command
    const char *helo = "HELO localhost\r\n";
    send(sockfd, helo, strlen(helo), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // SMTP AUTH, assuming plain text for demonstration
    const char *auth = "AUTH LOGIN\r\n";
    send(sockfd, auth, strlen(auth), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Base64-encoded username
    const char *username = "user@example.com\r\n"; // Replace with actual username
    send(sockfd, username, strlen(username), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Base64-encoded password
    const char *password = "password\r\n"; // Replace with actual password
    send(sockfd, password, strlen(password), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Sending MAIL FROM command
    const char *mail_from = "MAIL FROM:<sender@example.com>\r\n"; // Sender's email address
    send(sockfd, mail_from, strlen(mail_from), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Sending RCPT TO command
    const char *rcpt_to = "RCPT TO:<recipient@example.com>\r\n"; // Recipient's email address
    send(sockfd, rcpt_to, strlen(rcpt_to), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Indicating the start of the email body
    const char *data = "DATA\r\n";
    send(sockfd, data, strlen(data), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Email header and body
    const char *email_body = "Subject: Test Email\r\n"
                             "From: sender@example.com\r\n"
                             "To: recipient@example.com\r\n"
                             "\r\n"
                             "Hello, this is a test email sent from an SMTP client written in C!\r\n"
                             ".\r\n"; // The "." indicates the end of the email
    send(sockfd, email_body, strlen(email_body), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Sending QUIT command to close the connection
    const char *quit = "QUIT\r\n";
    send(sockfd, quit, strlen(quit), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);
}

int main() {
    struct sockaddr_in server_addr;
    int sockfd;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return EXIT_FAILURE;
    }

    // Set up server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace with actual IP or use inet_pton for hostname

    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to the server failed");
        close(sockfd);
        return EXIT_FAILURE;
    }

    printf("Connected to SMTP server at %s:%d\n", SERVER, PORT);
    communicate_with_server(sockfd);

    // Close socket
    close(sockfd);
    printf("Disconnected from SMTP server.\n");

    return EXIT_SUCCESS;
}