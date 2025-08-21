//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT 25

int main() {
    // Let's start by creating a socket, shall we?
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    // Now, let's tell the socket where we want to send our emails.
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }

    // Time to connect!
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        return 1;
    }

    // Let's say hello to the SMTP server!
    char buffer[1024];
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("Server: %s", buffer);

    // Now, let's send our email!
    const char *ehlo = "EHLO localhost\r\n";
    if (send(sockfd, ehlo, strlen(ehlo), 0) < 0) {
        perror("send");
        return 1;
    }
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("Server: %s", buffer);

    const char *mail_from = "MAIL FROM: <sender@example.com>\r\n";
    if (send(sockfd, mail_from, strlen(mail_from), 0) < 0) {
        perror("send");
        return 1;
    }
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("Server: %s", buffer);

    const char *rcpt_to = "RCPT TO: <recipient@example.com>\r\n";
    if (send(sockfd, rcpt_to, strlen(rcpt_to), 0) < 0) {
        perror("send");
        return 1;
    }
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("Server: %s", buffer);

    const char *data = "DATA\r\n";
    if (send(sockfd, data, strlen(data), 0) < 0) {
        perror("send");
        return 1;
    }
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("Server: %s", buffer);

    const char *message_body = "Hello, world!\nThis is an email sent using a C SMTP client.\n";
    if (send(sockfd, message_body, strlen(message_body), 0) < 0) {
        perror("send");
        return 1;
    }

    const char *dot = ".\r\n";
    if (send(sockfd, dot, strlen(dot), 0) < 0) {
        perror("send");
        return 1;
    }
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("Server: %s", buffer);

    const char *quit = "QUIT\r\n";
    if (send(sockfd, quit, strlen(quit), 0) < 0) {
        perror("send");
        return 1;
    }
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }
    printf("Server: %s", buffer);

    // We're all done! Let's wave goodbye to the socket.
    close(sockfd);

    return 0;
}