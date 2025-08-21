//MISTRAL-7B DATASET v1.0 Category: Email Client ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAXLINE 1024

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int sockfd;
    struct sockaddr_in servaddr;
    char buffer[MAXLINE];
    char *recipient, *subject, *message;
    size_t recipients_len, subjects_len, messages_len;

    recipient = "user@example.com";
    subject = "Hello World";
    message = "This is a test email.";

    recipients_len = strlen(recipient) + 1;
    subjects_len = strlen(subject) + 1;
    messages_len = strlen(message) + 1;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) die("socket");

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr);

    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0)
        die("connect");

    send(sockfd, "EHLO localhost\r\n", 7, 0);
    recv(sockfd, buffer, MAXLINE, 0);

    send(sockfd, "MAIL FROM: <localhost>\r\n", 18, 0);
    recv(sockfd, buffer, MAXLINE, 0);

    send(sockfd, "RCPT TO: <%.*s>\r\n", recipients_len, recipient);
    recv(sockfd, buffer, MAXLINE, 0);

    send(sockfd, "DATA\r\n", 4, 0);
    recv(sockfd, buffer, MAXLINE, 0);

    sprintf(buffer, "From: localhost\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    sprintf(buffer, "To: %.*s\r\n", recipients_len, recipient);
    send(sockfd, buffer, strlen(buffer), 0);
    sprintf(buffer, "Subject: %.*s\r\n", subjects_len, subject);
    send(sockfd, buffer, strlen(buffer), 0);
    sprintf(buffer, "\r\n%.*s\r\n.\r\n", messages_len, message);
    send(sockfd, buffer, strlen(buffer), 0);

    close(sockfd);

    printf("Email sent to %s\n", recipient);
    return EXIT_SUCCESS;
}