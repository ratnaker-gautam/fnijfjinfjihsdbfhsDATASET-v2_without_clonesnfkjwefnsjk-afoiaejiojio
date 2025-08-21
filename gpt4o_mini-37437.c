//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_BUFFER 1024
#define SMTP_PORT 587
#define SMTP_SERVER "smtp.yourmailprovider.com"
#define YOUR_EMAIL "your_email@example.com"
#define YOUR_PASSWORD "your_password"

void send_command(int sockfd, const char *command, char *buffer) {
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, buffer, MAX_BUFFER, 0);
}

void email_client(const char *to_email, const char *subject, const char *body) {
    struct sockaddr_in server_address;
    char buffer[MAX_BUFFER];
    int sockfd;

    // Creating socket for SMTP
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    // Prepare the server address structure
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, SMTP_SERVER, &server_address.sin_addr);

    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Connection to SMTP server failed");
        exit(EXIT_FAILURE);
    }
    
    // Receive server response
    recv(sockfd, buffer, MAX_BUFFER, 0);
    printf("Server: %s", buffer);

    // HELO command
    send_command(sockfd, "EHLO localhost\r\n", buffer);
    printf("Server: %s", buffer);

    // Start TLS command (optional depending on server)
    send_command(sockfd, "STARTTLS\r\n", buffer);
    printf("Server: %s", buffer);

    // Here, in a real app you would initiate TLS

    // AUTH LOGIN command
    send_command(sockfd, "AUTH LOGIN\r\n", buffer);
    printf("Server: %s", buffer);

    // Sending Email and Password in Base64 format
    send_command(sockfd, "base64_encoded_email\r\n", buffer); // Provide base64 encoded email
    printf("Server: %s", buffer);
    send_command(sockfd, "base64_encoded_password\r\n", buffer); // Provide base64 encoded password
    printf("Server: %s", buffer);

    // Specify recipient
    snprintf(buffer, sizeof(buffer), "MAIL FROM: <%s>\r\n", YOUR_EMAIL);
    send_command(sockfd, buffer, buffer);
    printf("Server: %s", buffer);

    snprintf(buffer, sizeof(buffer), "RCPT TO: <%s>\r\n", to_email);
    send_command(sockfd, buffer, buffer);
    printf("Server: %s", buffer);

    // Begin the email data
    send_command(sockfd, "DATA\r\n", buffer);
    printf("Server: %s", buffer);

    // Email headers
    sprintf(buffer, "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, YOUR_EMAIL, to_email, body);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, MAX_BUFFER, 0);
    printf("Server: %s", buffer);

    // Close the connection
    send_command(sockfd, "QUIT\r\n", buffer);
    printf("Server: %s", buffer);

    // Clean up
    close(sockfd);
}

int main() {
    const char *to_email = "recipient@example.com";
    const char *subject = "Hello from C Email Client";
    const char *body = "This is a test email sent from a simple C program! Enjoy coding!";

    printf("Starting email client...\n");
    email_client(to_email, subject, body);
    printf("Email sent successfully!\n");

    return 0;
}