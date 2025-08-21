//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SMTP_PORT 25

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    struct sockaddr_in serveraddr;
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(SMTP_PORT);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send the HELO command
    char *helo = "HELO localhost\r\n";
    if (send(sockfd, helo, strlen(helo), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server's response
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the server's response
    printf("%s", buffer);

    // Send the MAIL FROM command
    char *mail_from = "MAIL FROM: <me@example.com>\r\n";
    if (send(sockfd, mail_from, strlen(mail_from), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server's response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the server's response
    printf("%s", buffer);

    // Send the RCPT TO command
    char *rcpt_to = "RCPT TO: <you@example.com>\r\n";
    if (send(sockfd, rcpt_to, strlen(rcpt_to), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server's response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the server's response
    printf("%s", buffer);

    // Send the DATA command
    char *data = "DATA\r\n";
    if (send(sockfd, data, strlen(data), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server's response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the server's response
    printf("%s", buffer);

    // Send the email body
    char *body = "This is the body of the email.\r\n";
    if (send(sockfd, body, strlen(body), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Send the dot command to indicate the end of the email body
    char *dot = ".\r\n";
    if (send(sockfd, dot, strlen(dot), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server's response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the server's response
    printf("%s", buffer);

    // Send the QUIT command
    char *quit = "QUIT\r\n";
    if (send(sockfd, quit, strlen(quit), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server's response
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the server's response
    printf("%s", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}