//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: Dennis Ritchie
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

int connect_to_smtp(const char *server) {
    int sockfd;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("ERROR opening socket");
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, server, &serv_addr.sin_addr) <= 0) {
        error("ERROR converting address");
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("ERROR connecting");
    }

    return sockfd;
}

void send_command(int sockfd, const char *command) {
    char buffer[BUFFER_SIZE];
    snprintf(buffer, sizeof(buffer), "%s\r\n", command);
    send(sockfd, buffer, strlen(buffer), 0);

    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("Response: %s", buffer);
}

void send_email(int sockfd, const char *from, const char *to, const char *subject, const char *body) {
    send_command(sockfd, "HELO localhost");
    send_command(sockfd, "MAIL FROM: <from@example.com>");
    send_command(sockfd, "RCPT TO: <to@example.com>");
    send_command(sockfd, "DATA");

    char message[BUFFER_SIZE];
    snprintf(message, sizeof(message),
             "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n.\r\n",
             from, to, subject, body);
    send(sockfd, message, strlen(message), 0);

    send_command(sockfd, "QUIT");
}

int main() {
    const char *smtp_server = "127.0.0.1"; // Change this to your SMTP server
    const char *from = "sender@example.com";
    const char *to = "recipient@example.com";
    const char *subject = "Test Email";
    const char *body = "This is a test email sent from a C email client.";

    int sockfd = connect_to_smtp(smtp_server);
    send_email(sockfd, from, to, subject, body);

    close(sockfd);
    return 0;
}