//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: distributed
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

int create_socket(const char *hostname) {
    int sockfd;
    struct sockaddr_in serv_addr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("Socket creation failed");
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, hostname, &serv_addr.sin_addr) <= 0) {
        error("Invalid address or Address not supported");
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("Connection failed");
    }
    return sockfd;
}

void send_command(int sockfd, const char *cmd) {
    if (send(sockfd, cmd, strlen(cmd), 0) < 0) {
        error("Send failed");
    }
}

void receive_response(int sockfd) {
    char buffer[BUFFER_SIZE];

    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        error("Receive failed");
    }
    printf("Server response: %s", buffer);
}

void send_mail(int sockfd, const char *from, const char *to, const char *subject, const char *body) {
    char command[BUFFER_SIZE];

    snprintf(command, sizeof(command), "HELO localhost\r\n");
    send_command(sockfd, command);
    receive_response(sockfd);

    snprintf(command, sizeof(command), "MAIL FROM:<%s>\r\n", from);
    send_command(sockfd, command);
    receive_response(sockfd);

    snprintf(command, sizeof(command), "RCPT TO:<%s>\r\n", to);
    send_command(sockfd, command);
    receive_response(sockfd);

    snprintf(command, sizeof(command), "DATA\r\n");
    send_command(sockfd, command);
    receive_response(sockfd);

    snprintf(command, sizeof(command), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send_command(sockfd, command);
    receive_response(sockfd);

    snprintf(command, sizeof(command), "QUIT\r\n");
    send_command(sockfd, command);
    receive_response(sockfd);
}

int main() {
    const char *hostname = "mail.example.com";  // Change to your SMTP server
    const char *from = "sender@example.com";    // Change to the sender's email
    const char *to = "receiver@example.com";     // Change to the receiver's email
    const char *subject = "Test Email";
    const char *body = "Hello, this is a test email sent from my SMTP client.";

    int sockfd = create_socket(hostname);

    send_mail(sockfd, from, to, subject, body);

    close(sockfd);
    return 0;
}