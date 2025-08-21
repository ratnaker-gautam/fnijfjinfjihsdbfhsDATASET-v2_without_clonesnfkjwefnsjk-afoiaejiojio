//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER "smtp.example.com"
#define PORT 25
#define MAX_BUFFER 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[MAX_BUFFER];

    // Initialize socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("ERROR opening socket");
    }

    // Prepare the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    
    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, SERVER, &server_addr.sin_addr) <= 0) {
        error("Invalid address/ Address not supported");
    }

    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection failed");
    }

    // Read server response
    memset(buffer, 0, MAX_BUFFER);
    read(sockfd, buffer, MAX_BUFFER - 1);
    printf("Server: %s", buffer);

    // Send EHLO command
    const char *ehlo_cmd = "EHLO client.example.com\r\n";
    write(sockfd, ehlo_cmd, strlen(ehlo_cmd));
    read(sockfd, buffer, MAX_BUFFER - 1);
    printf("Server: %s", buffer);

    // Send MAIL FROM command
    const char *mail_from = "MAIL FROM:<sender@example.com>\r\n";
    write(sockfd, mail_from, strlen(mail_from));
    read(sockfd, buffer, MAX_BUFFER - 1);
    printf("Server: %s", buffer);

    // Send RCPT TO command
    const char *rcpt_to = "RCPT TO:<recipient@example.com>\r\n";
    write(sockfd, rcpt_to, strlen(rcpt_to));
    read(sockfd, buffer, MAX_BUFFER - 1);
    printf("Server: %s", buffer);

    // Send DATA command
    const char *data_cmd = "DATA\r\n";
    write(sockfd, data_cmd, strlen(data_cmd));
    read(sockfd, buffer, MAX_BUFFER - 1);
    printf("Server: %s", buffer);

    // Send email content
    const char *email_content = "Subject: Test Email\r\n\r\nThis is a test email sent from a simple SMTP client.\r\n.\r\n";
    write(sockfd, email_content, strlen(email_content));
    read(sockfd, buffer, MAX_BUFFER - 1);
    printf("Server: %s", buffer);

    // Send QUIT command
    const char *quit_cmd = "QUIT\r\n";
    write(sockfd, quit_cmd, strlen(quit_cmd));
    read(sockfd, buffer, MAX_BUFFER - 1);
    printf("Server: %s", buffer);

    // Close the socket
    close(sockfd);
    return 0;
}