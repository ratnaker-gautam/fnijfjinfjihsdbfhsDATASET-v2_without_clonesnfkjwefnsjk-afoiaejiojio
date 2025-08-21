//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_BUFFER 1024
#define SMTP_PORT 25

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int connect_to_server(const char *hostname) {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Error opening socket");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(hostname);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Error connecting to server");
    }

    return sockfd;
}

void send_command(int sockfd, const char *command) {
    send(sockfd, command, strlen(command), 0);
    char response[MAX_BUFFER];
    recv(sockfd, response, MAX_BUFFER - 1, 0);
    printf("Server response: %s\n", response);
}

void smtp_client(const char *hostname, const char *from, const char *to, const char *subject, const char *body) {
    int sockfd = connect_to_server(hostname);

    char command[MAX_BUFFER];

    recv(sockfd, command, MAX_BUFFER - 1, 0);
    printf("Server response: %s\n", command);

    sprintf(command, "HELO %s\r\n", hostname);
    send_command(sockfd, command);

    sprintf(command, "MAIL FROM:<%s>\r\n", from);
    send_command(sockfd, command);

    sprintf(command, "RCPT TO:<%s>\r\n", to);
    send_command(sockfd, command);

    sprintf(command, "DATA\r\n");
    send_command(sockfd, command);

    sprintf(command, "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send_command(sockfd, command);

    sprintf(command, "QUIT\r\n");
    send_command(sockfd, command);

    close(sockfd);
}

int main() {
    const char *hostname = "127.0.0.1"; // SMTP server address
    const char *from = "sender@example.com";
    const char *to = "recipient@example.com";
    const char *subject = "Test Email";
    const char *body = "Hello, this is a test email sent from a simple SMTP client in C!";

    smtp_client(hostname, from, to, subject, body);
    return 0;
}