//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 587
#define BUF_SIZE 1024

void send_email(const char *smtp_server, const char *from, const char *to, const char *subject, const char *body) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUF_SIZE];
    int bytes_read;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, smtp_server, &server_addr.sin_addr);

    // Connect to the SMTP server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to SMTP server failed");
        exit(EXIT_FAILURE);
    }

    // Read server greeting
    memset(buffer, 0, BUF_SIZE);
    bytes_read = read(sock, buffer, BUF_SIZE - 1);
    printf("%s", buffer);

    // Send HELO
    snprintf(buffer, sizeof(buffer), "HELO localhost\r\n");
    send(sock, buffer, strlen(buffer), 0);
    read(sock, buffer, BUF_SIZE - 1);
    printf("%s", buffer);

    // Send MAIL FROM
    snprintf(buffer, sizeof(buffer), "MAIL FROM:<%s>\r\n", from);
    send(sock, buffer, strlen(buffer), 0);
    read(sock, buffer, BUF_SIZE - 1);
    printf("%s", buffer);

    // Send RCPT TO
    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", to);
    send(sock, buffer, strlen(buffer), 0);
    read(sock, buffer, BUF_SIZE - 1);
    printf("%s", buffer);

    // Send DATA
    snprintf(buffer, sizeof(buffer), "DATA\r\n");
    send(sock, buffer, strlen(buffer), 0);
    read(sock, buffer, BUF_SIZE - 1);
    printf("%s", buffer);

    // Send email headers and body
    snprintf(buffer, sizeof(buffer), "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, from, to, body);
    send(sock, buffer, strlen(buffer), 0);
    read(sock, buffer, BUF_SIZE - 1);
    printf("%s", buffer);

    // Send QUIT
    snprintf(buffer, sizeof(buffer), "QUIT\r\n");
    send(sock, buffer, strlen(buffer), 0);
    read(sock, buffer, BUF_SIZE - 1);
    printf("%s", buffer);

    // Close the socket
    close(sock);
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <smtp_server> <from> <to> <subject>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *smtp_server = argv[1];
    const char *from = argv[2];
    const char *to = argv[3];
    const char *subject = argv[4];
    const char *body = "Hello, this is a test email from my C email client!\n";

    send_email(smtp_server, from, to, subject, body);
    
    return 0;
}