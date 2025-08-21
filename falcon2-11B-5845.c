//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

int connect_to_smtp(const char *host, int port) {
    struct sockaddr_in server;
    int sockfd;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = inet_addr(host);

    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

int send_email(int sockfd, const char *to, const char *subject, const char *body) {
    char msg[1024];

    snprintf(msg, sizeof(msg), "HELO example.com\r\n");
    if (write(sockfd, msg, strlen(msg)) < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    snprintf(msg, sizeof(msg), "MAIL FROM:<user@example.com>\r\n");
    if (write(sockfd, msg, strlen(msg)) < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    snprintf(msg, sizeof(msg), "RCPT TO:<%s>\r\n", to);
    if (write(sockfd, msg, strlen(msg)) < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    snprintf(msg, sizeof(msg), "DATA\r\n");
    if (write(sockfd, msg, strlen(msg)) < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    snprintf(msg, sizeof(msg), "From: %s\r\n", subject);
    if (write(sockfd, msg, strlen(msg)) < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    snprintf(msg, sizeof(msg), "To: %s\r\n", to);
    if (write(sockfd, msg, strlen(msg)) < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    snprintf(msg, sizeof(msg), "Subject: %s\r\n", subject);
    if (write(sockfd, msg, strlen(msg)) < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    snprintf(msg, sizeof(msg), "Content-Type: text/plain\r\n");
    if (write(sockfd, msg, strlen(msg)) < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    snprintf(msg, sizeof(msg), "\r\n");
    if (write(sockfd, msg, strlen(msg)) < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    snprintf(msg, sizeof(msg), "This is the email body\r\n.");
    if (write(sockfd, msg, strlen(msg)) < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    snprintf(msg, sizeof(msg), "QUIT\r\n");
    if (write(sockfd, msg, strlen(msg)) < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    if (read(sockfd, msg, 1) < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    if (msg[0]!= '2') {
        printf("SMTP server response: %s\n", msg);
        exit(EXIT_FAILURE);
    }

    close(sockfd);
    return 0;
}

int close_connection(int sockfd) {
    if (close(sockfd) < 0) {
        perror("close");
        exit(EXIT_FAILURE);
    }

    return 0;
}

int main() {
    const char *host = "smtp.example.com";
    const char *port = "25";
    const char *to = "recipient@example.com";
    const char *subject = "SMTP Client";
    const char *body = "This is a test email sent by the SMTP client program.";

    int sockfd = connect_to_smtp(host, atoi(port));
    if (sockfd < 0) {
        perror("connect_to_smtp");
        exit(EXIT_FAILURE);
    }

    int ret = send_email(sockfd, to, subject, body);
    if (ret < 0) {
        perror("send_email");
        exit(EXIT_FAILURE);
    }

    ret = close_connection(sockfd);
    if (ret < 0) {
        perror("close_connection");
        exit(EXIT_FAILURE);
    }

    return 0;
}