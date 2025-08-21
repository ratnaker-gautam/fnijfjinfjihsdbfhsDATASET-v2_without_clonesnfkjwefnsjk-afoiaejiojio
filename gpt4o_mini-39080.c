//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define BUFFER_SIZE 1024
#define SMTP_PORT 587

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_email(const char *smtp_server, const char *from, const char *to, const char *subject, const char *body) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char message[BUFFER_SIZE * 10];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error("ERROR opening socket");

    // Server address settings
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, smtp_server, &server_addr.sin_addr) <= 0) {
        error("Invalid SMTP IP address");
    }

    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection failed");
    }

    // Read server response
    read(sockfd, buffer, sizeof(buffer));
    printf("SMTP Server: %s", buffer);

    // Send HELO command
    sprintf(message, "HELO %s\r\n", smtp_server);
    send(sockfd, message, strlen(message), 0);
    read(sockfd, buffer, sizeof(buffer));
    
    // Send MAIL FROM command
    sprintf(message, "MAIL FROM:<%s>\r\n", from);
    send(sockfd, message, strlen(message), 0);
    read(sockfd, buffer, sizeof(buffer));

    // Send RCPT TO command
    sprintf(message, "RCPT TO:<%s>\r\n", to);
    send(sockfd, message, strlen(message), 0);
    read(sockfd, buffer, sizeof(buffer));

    // Send DATA command
    send(sockfd, "DATA\r\n", 7, 0);
    read(sockfd, buffer, sizeof(buffer));

    // Send email header and body
    sprintf(message, "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n.\r\n", from, to, subject, body);
    send(sockfd, message, strlen(message), 0);
    read(sockfd, buffer, sizeof(buffer));

    // Send QUIT command
    send(sockfd, "QUIT\r\n", 7, 0);
    read(sockfd, buffer, sizeof(buffer));

    // Close the socket
    close(sockfd);
    printf("Email sent successfully!\n");
}

int main(int argc, char *argv[]) {
    if (argc != 6) {
        fprintf(stderr, "Usage: %s <smtp_server> <from_email> <to_email> <subject> <body>\n", argv[0]);
        exit(1);
    }

    const char *smtp_server = argv[1];
    const char *from = argv[2];
    const char *to = argv[3];
    const char *subject = argv[4];
    const char *body = argv[5];

    send_email(smtp_server, from, to, subject, body);

    return 0;
}