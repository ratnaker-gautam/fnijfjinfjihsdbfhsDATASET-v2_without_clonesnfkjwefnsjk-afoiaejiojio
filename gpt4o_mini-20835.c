//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void send_command(int sockfd, const char *command, char *response) {
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, response, BUFFER_SIZE - 1, 0);
    printf("Server: %s", response);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Create TCP socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace with SMTP server address

    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to SMTP server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Read server welcome message
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    printf("Server: %s", buffer);

    // Send HELO command
    send_command(sockfd, "HELO localhost\r\n", buffer);

    // Send MAIL FROM command
    const char *from_email = "sender@example.com"; // Replace with sender email
    snprintf(buffer, sizeof(buffer), "MAIL FROM:<%s>\r\n", from_email);
    send_command(sockfd, buffer, buffer);

    // Send RCPT TO command
    const char *to_email = "recipient@example.com"; // Replace with recipient email
    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", to_email);
    send_command(sockfd, buffer, buffer);

    // Send DATA command
    send_command(sockfd, "DATA\r\n", buffer);

    // Send email content
    const char *email_content = "Subject: Test Email\r\n"
                                "This is a test email sent from a simple SMTP client.\r\n"
                                ".\r\n"; // Note the dot on a line by itself to end the DATA section
    send(sockfd, email_content, strlen(email_content), 0);
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    printf("Server: %s", buffer);

    // Send QUIT command to close connection
    send_command(sockfd, "QUIT\r\n", buffer);

    // Close the socket
    close(sockfd);
    return 0;
}