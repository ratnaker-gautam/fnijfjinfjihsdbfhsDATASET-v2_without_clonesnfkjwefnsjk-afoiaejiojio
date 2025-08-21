//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int sockfd;
    struct sockaddr_in serv_addr;
    char buffer[1024];
    char *hello = "HELO localhost\r\n";
    char *mail_from = "MAIL FROM: <sender@example.com>\r\n";
    char *rcpt_to = "RCPT TO: <recipient@example.com>\r\n";
    char *data = "DATA\r\n";
    char *body = "This is the body of the email.\r\n";
    char *quit = "QUIT\r\n";

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        return 1;
    }

    // Initialize the server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(25);
    serv_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        return 1;
    }

    // Send the HELO command
    if (send(sockfd, hello, strlen(hello), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the server response
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the MAIL FROM command
    if (send(sockfd, mail_from, strlen(mail_from), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the server response
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the RCPT TO command
    if (send(sockfd, rcpt_to, strlen(rcpt_to), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the server response
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the DATA command
    if (send(sockfd, data, strlen(data), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the server response
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the email body
    if (send(sockfd, body, strlen(body), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send the CRLF to terminate the message
    if (send(sockfd, "\r\n", 2, 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the server response
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return 1;
    }

    // Send the QUIT command
    if (send(sockfd, quit, strlen(quit), 0) < 0) {
        perror("send");
        return 1;
    }

    // Close the socket
    close(sockfd);

    return 0;
}