//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

void error_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *cmd) {
    send(sockfd, cmd, strlen(cmd), 0);
    printf(">> %s", cmd);
}

void read_response(int sockfd) {
    char buffer[BUFFER_SIZE] = {0};
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("<< %s", buffer);
}

int main() {
    const char *smtp_server = "smtp.example.com"; // replace with your SMTP server
    const char *from = "you@example.com";
    const char *to = "recipient@example.com";
    const char *subject = "Test Email";
    const char *body = "This is a test email sent from a simple C SMTP client.";

    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error_exit("Error creating socket");
    }

    // Define server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(587); // SMTP port
    if (inet_pton(AF_INET, smtp_server, &server_addr.sin_addr) <= 0) {
        error_exit("Invalid address for SMTP server");
    }

    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_exit("Connection failed");
    }

    read_response(sockfd);  // Server's greeting

    // HELO command
    send_command(sockfd, "HELO localhost\r\n");
    read_response(sockfd);

    // AUTH command (if required, modify based on your needs)
    send_command(sockfd, "AUTH LOGIN\r\n");
    read_response(sockfd);
    // Note: You would normally encode username/password in BASE64 here

    // Send MAIL FROM command
    char mail_from_cmd[BUFFER_SIZE];
    snprintf(mail_from_cmd, sizeof(mail_from_cmd), "MAIL FROM:<%s>\r\n", from);
    send_command(sockfd, mail_from_cmd);
    read_response(sockfd);

    // Send RCPT TO command
    char rcpt_to_cmd[BUFFER_SIZE];
    snprintf(rcpt_to_cmd, sizeof(rcpt_to_cmd), "RCPT TO:<%s>\r\n", to);
    send_command(sockfd, rcpt_to_cmd);
    read_response(sockfd);

    // Send DATA command
    send_command(sockfd, "DATA\r\n");
    read_response(sockfd);

    // Send email headers and body
    char data[BUFFER_SIZE];
    snprintf(data, sizeof(data), "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, from, to, body);
    send_command(sockfd, data);
    read_response(sockfd);

    // Send QUIT command
    send_command(sockfd, "QUIT\r\n");
    read_response(sockfd);

    // Close socket
    close(sockfd);
    return 0;
}