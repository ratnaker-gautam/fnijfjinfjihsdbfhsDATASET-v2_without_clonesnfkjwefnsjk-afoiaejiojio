//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: innovative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_smtp_command(int sockfd, const char *command) {
    send(sockfd, command, strlen(command), 0);
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    buffer[BUFFER_SIZE - 1] = '\0'; // Ensure null-termination
    printf("%s", buffer);
}

int main() {
    const char *smtp_server = "smtp.example.com"; // Change this to your SMTP server
    const char *sender = "your_email@example.com"; // Email address of the sender
    const char *recipient = "recipient@example.com"; // Email address of the recipient
    const char *subject = "Test Subject";
    const char *body = "This is a test email body.";
    
    int sockfd;
    struct sockaddr_in server_addr;

    // Step 1: Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error("ERROR opening socket");

    // Step 2: Setting up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    
    // Step 3: Resolve the SMTP server address
    if (inet_pton(AF_INET, smtp_server, &server_addr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid address or address not supported: %s\n", smtp_server);
        close(sockfd);
        exit(1);
    }

    // Step 4: Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to SMTP server failed");
    }

    // Step 5: Read the server's response
    send_smtp_command(sockfd, "HELO localhost\r\n");

    // Step 6: Send the MAIL FROM command
    char mail_from_command[BUFFER_SIZE];
    snprintf(mail_from_command, sizeof(mail_from_command), "MAIL FROM:<%s>\r\n", sender);
    send_smtp_command(sockfd, mail_from_command);

    // Step 7: Send the RCPT TO command
    char rcpt_to_command[BUFFER_SIZE];
    snprintf(rcpt_to_command, sizeof(rcpt_to_command), "RCPT TO:<%s>\r\n", recipient);
    send_smtp_command(sockfd, rcpt_to_command);

    // Step 8: Send the DATA command
    send_smtp_command(sockfd, "DATA\r\n");

    // Step 9: Construct the email header and body
    char email[BUFFER_SIZE];
    snprintf(email, sizeof(email),
             "From: %s\r\n"
             "To: %s\r\n"
             "Subject: %s\r\n"
             "\r\n"
             "%s\r\n"
             ".\r\n", sender, recipient, subject, body);

    // Step 10: Send the email
    send(sockfd, email, strlen(email), 0);
    recv(sockfd, email, BUFFER_SIZE - 1, 0); // Read response after DATA
    email[BUFFER_SIZE - 1] = '\0';
    printf("%s", email);

    // Step 11: Send the QUIT command
    send_smtp_command(sockfd, "QUIT\r\n");

    // Step 12: Close the socket
    close(sockfd);
    return 0;
}