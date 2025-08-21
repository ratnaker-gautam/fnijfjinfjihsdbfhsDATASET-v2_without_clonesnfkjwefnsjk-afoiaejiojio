//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER_PORT 587
#define BUFFER_SIZE 1024

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *command) {
    send(sockfd, command, strlen(command), 0);
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    buffer[BUFFER_SIZE - 1] = '\0';
    printf("%s", buffer);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        handle_error("Socket creation failed");
    }

    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Use your SMTP server IP

    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handle_error("Connection to the server failed");
    }

    // Read server response
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    buffer[BUFFER_SIZE - 1] = '\0';
    printf("%s", buffer);

    // Sending HELO command
    send_command(sockfd, "HELO localhost\r\n");

    // Sending AUTH LOGIN command
    send_command(sockfd, "AUTH LOGIN\r\n");

    // Credentials (base64 encoded username and password)
    const char *username = "your_email@example.com";
    const char *password = "your_password"; // Replace with actual passwords

    // Sending Username
    send_command(sockfd, "your_base64_encoded_username\r\n");
    // Sending Password
    send_command(sockfd, "your_base64_encoded_password\r\n");

    // Sending MAIL FROM command
    send_command(sockfd, "MAIL FROM:<your_email@example.com>\r\n");

    // Sending RCPT TO command
    send_command(sockfd, "RCPT TO:<recipient@example.com>\r\n");

    // Sending DATA command
    send_command(sockfd, "DATA\r\n");

    // Sending email body
    const char *email_body = "Subject: Test Email\r\n\r\nThis is a test email.\r\n.\r\n";
    send(sockfd, email_body, strlen(email_body), 0);

    // Ending the email session
    send_command(sockfd, "QUIT\r\n");

    // Close the socket
    close(sockfd);

    return 0;
}