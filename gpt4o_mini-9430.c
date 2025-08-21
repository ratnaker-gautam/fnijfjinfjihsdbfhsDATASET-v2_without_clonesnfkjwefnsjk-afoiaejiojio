//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int create_socket() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("ERROR opening socket");
    return sockfd;
}

void connect_to_server(int sockfd, const char *hostname) {
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, hostname, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        error("ERROR connecting to server");
}

void send_command(int sockfd, const char *cmd) {
    send(sockfd, cmd, strlen(cmd), 0);
}

void receive_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    printf("%s", buffer);
}

void smtp_client(const char *server, const char *sender, const char *recipient, const char *message) {
    int sockfd = create_socket();
    connect_to_server(sockfd, (char *)server);

    receive_response(sockfd);

    send_command(sockfd, "HELO localhost\r\n");
    receive_response(sockfd);

    char mail_from[BUFFER_SIZE];
    snprintf(mail_from, BUFFER_SIZE, "MAIL FROM:<%s>\r\n", sender);
    send_command(sockfd, mail_from);
    receive_response(sockfd);

    char rcpt_to[BUFFER_SIZE];
    snprintf(rcpt_to, BUFFER_SIZE, "RCPT TO:<%s>\r\n", recipient);
    send_command(sockfd, rcpt_to);
    receive_response(sockfd);

    send_command(sockfd, "DATA\r\n");
    receive_response(sockfd);

    send_command(sockfd, message);
    send_command(sockfd, "\r\n.\r\n");
    receive_response(sockfd);

    send_command(sockfd, "QUIT\r\n");
    receive_response(sockfd);

    close(sockfd);
}

int main() {
    const char *server = "127.0.0.1";  // SMTP server address
    const char *sender = "sender@example.com";  // Sender email
    const char *recipient = "recipient@example.com";  // Recipient email

    const char *message = 
        "Subject: Test Email\r\n"
        "From: sender@example.com\r\n"
        "To: recipient@example.com\r\n"
        "\r\n"
        "This is a test email sent from a simple SMTP client in C!\r\n";

    smtp_client(server, sender, recipient, message);
    return 0;
}