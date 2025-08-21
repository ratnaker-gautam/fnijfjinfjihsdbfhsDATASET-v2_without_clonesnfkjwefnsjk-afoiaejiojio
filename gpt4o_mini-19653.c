//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 25 // Default SMTP port
#define MAXBUFFER 1024

// Function to handle communication with the SMTP server
void communicate_with_smtp(int sockfd) {
    char buffer[MAXBUFFER];

    // Reading server response
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Sending HELO command
    const char *hello = "HELO localhost\r\n";
    send(sockfd, hello, strlen(hello), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Sending MAIL FROM command
    const char *mail_from = "MAIL FROM:<sender@example.com>\r\n";
    send(sockfd, mail_from, strlen(mail_from), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Sending RCPT TO command
    const char *rcpt_to = "RCPT TO:<recipient@example.com>\r\n";
    send(sockfd, rcpt_to, strlen(rcpt_to), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Sending DATA command
    const char *data_cmd = "DATA\r\n";
    send(sockfd, data_cmd, strlen(data_cmd), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Sending email content
    const char *email_content = "Subject: Test Email\r\n"
                                "This is a test email sent from a C SMTP client.\r\n.\r\n";
    send(sockfd, email_content, strlen(email_content), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Sending QUIT command
    const char *quit = "QUIT\r\n";
    send(sockfd, quit, strlen(quit), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);
}

// Main function: The entry point of the program
int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    // Create a socket for communication
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }
    
    // Setting up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("your.smtp.server.ip");  // Replace with your SMTP server IP
    
    // Connecting to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to connect to SMTP server");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Interactive communication with the SMTP server
    communicate_with_smtp(sockfd);

    // Closing the socket
    close(sockfd);
    return 0;
}