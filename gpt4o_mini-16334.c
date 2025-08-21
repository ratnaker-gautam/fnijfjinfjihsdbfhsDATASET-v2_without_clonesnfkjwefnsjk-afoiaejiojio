//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define SMTP_PORT 587

void check_response(int sockfd, const char *msg) {
    char buffer[BUFFER_SIZE];
    read(sockfd, buffer, sizeof(buffer) - 1);
    printf("%s: %s", msg, buffer);
}

void send_email(const char *smtp_server, const char *from, const char *to, const char *subject, const char *body) {
    int sockfd;
    struct sockaddr_in server_addr;
    
    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Server address setup
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(smtp_server);

    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to the SMTP server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Check server response
    check_response(sockfd, "Connected to SMTP server");

    // Send HELO command
    send(sockfd, "HELO client.example.com\r\n", strlen("HELO client.example.com\r\n"), 0);
    check_response(sockfd, "HELO command sent");

    // Send MAIL FROM command
    char mail_from_cmd[BUFFER_SIZE];
    snprintf(mail_from_cmd, sizeof(mail_from_cmd), "MAIL FROM:<%s>\r\n", from);
    send(sockfd, mail_from_cmd, strlen(mail_from_cmd), 0);
    check_response(sockfd, "MAIL FROM command sent");

    // Send RCPT TO command
    char rcpt_to_cmd[BUFFER_SIZE];
    snprintf(rcpt_to_cmd, sizeof(rcpt_to_cmd), "RCPT TO:<%s>\r\n", to);
    send(sockfd, rcpt_to_cmd, strlen(rcpt_to_cmd), 0);
    check_response(sockfd, "RCPT TO command sent");

    // Send DATA command
    send(sockfd, "DATA\r\n", strlen("DATA\r\n"), 0);
    check_response(sockfd, "DATA command sent");

    // Send email headers and body
    char email[BUFFER_SIZE];
    snprintf(email, sizeof(email),
             "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n.\r\n", from, to, subject, body);
    send(sockfd, email, strlen(email), 0);
    check_response(sockfd, "Email data sent");

    // Send QUIT command
    send(sockfd, "QUIT\r\n", strlen("QUIT\r\n"), 0);
    check_response(sockfd, "QUIT command sent");

    // Close socket
    close(sockfd);
    printf("Email sent successfully!\n");
}

int main() {
    char smtp_server[100];
    char from[100];
    char to[100];
    char subject[100];
    char body[500];

    printf("Welcome to the Happy C Email Client!\n");
    
    printf("Enter SMTP server (e.g., 192.168.1.1): ");
    fgets(smtp_server, sizeof(smtp_server), stdin);
    smtp_server[strcspn(smtp_server, "\n")] = 0; // Remove newline

    printf("Enter your email address: ");
    fgets(from, sizeof(from), stdin);
    from[strcspn(from, "\n")] = 0; // Remove newline

    printf("Enter recipient's email address: ");
    fgets(to, sizeof(to), stdin);
    to[strcspn(to, "\n")] = 0; // Remove newline

    printf("Enter email subject: ");
    fgets(subject, sizeof(subject), stdin);
    subject[strcspn(subject, "\n")] = 0; // Remove newline

    printf("Enter email body: ");
    fgets(body, sizeof(body), stdin);
    body[strcspn(body, "\n")] = 0; // Remove newline

    send_email(smtp_server, from, to, subject, body);
    
    return 0;
}