//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 25 // Default SMTP port
#define BUFFER_SIZE 1024

void checkError(int status, const char *msg) {
    if (status < 0) {
        perror(msg);
        exit(EXIT_FAILURE);
    }
}

void sendEmail(int sockfd, const char *from, const char *to, const char *subject, const char *body) {
    char buffer[BUFFER_SIZE];

    snprintf(buffer, sizeof(buffer), "HELO localhost\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    snprintf(buffer, sizeof(buffer), "MAIL FROM:<%s>\r\n", from);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", to);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    snprintf(buffer, sizeof(buffer), "DATA\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    snprintf(buffer, sizeof(buffer), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    snprintf(buffer, sizeof(buffer), "QUIT\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <from> <to> <subject> <body>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *from = argv[1];
    const char *to = argv[2];
    const char *subject = argv[3];
    const char *body = argv[4];

    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    checkError(sockfd, "socket");

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Change this to your SMTP server IP

    checkError(connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)), "connect");

    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    sendEmail(sockfd, from, to, subject, body);

    close(sockfd);
    return 0;
}