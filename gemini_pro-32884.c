//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#define SMTP_PORT 25

int main() {
    // Greet the server.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SMTP_PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        return EXIT_FAILURE;
    }
    char buffer[1024];
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s\n", buffer);

    // Send the sender's email address.
    sprintf(buffer, "MAIL FROM: <sender@example.com>\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s\n", buffer);

    // Send the recipient's email address.
    sprintf(buffer, "RCPT TO: <recipient@example.com>\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s\n", buffer);

    // Send the email data.
    sprintf(buffer, "DATA\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s\n", buffer);
    sprintf(buffer, "Subject: Test email\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    sprintf(buffer, "From: sender@example.com\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    sprintf(buffer, "To: recipient@example.com\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    sprintf(buffer, "\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    sprintf(buffer, "This is a test email.\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    sprintf(buffer, ".\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s\n", buffer);

    // Quit the server.
    sprintf(buffer, "QUIT\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s\n", buffer);
    close(sockfd);
    return EXIT_SUCCESS;
}