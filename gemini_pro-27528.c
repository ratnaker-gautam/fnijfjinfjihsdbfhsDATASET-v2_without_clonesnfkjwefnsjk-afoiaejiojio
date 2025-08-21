//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_LINE 1024

int main() {
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    // Set the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(25);
    if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        return 1;
    }

    // Send the HELO command
    char *helo = "HELO localhost\r\n";
    if (send(sockfd, helo, strlen(helo), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the HELO response
    char recvbuf[MAX_LINE];
    if (recv(sockfd, recvbuf, MAX_LINE, 0) < 0) {
        perror("recv");
        return 1;
    }

    // Print the HELO response
    printf("%s", recvbuf);

    // Send the MAIL FROM command
    char *mailfrom = "MAIL FROM: <sender@localhost>\r\n";
    if (send(sockfd, mailfrom, strlen(mailfrom), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the MAIL FROM response
    if (recv(sockfd, recvbuf, MAX_LINE, 0) < 0) {
        perror("recv");
        return 1;
    }

    // Print the MAIL FROM response
    printf("%s", recvbuf);

    // Send the RCPT TO command
    char *rcptto = "RCPT TO: <recipient@localhost>\r\n";
    if (send(sockfd, rcptto, strlen(rcptto), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the RCPT TO response
    if (recv(sockfd, recvbuf, MAX_LINE, 0) < 0) {
        perror("recv");
        return 1;
    }

    // Print the RCPT TO response
    printf("%s", recvbuf);

    // Send the DATA command
    char *data = "DATA\r\n";
    if (send(sockfd, data, strlen(data), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the DATA response
    if (recv(sockfd, recvbuf, MAX_LINE, 0) < 0) {
        perror("recv");
        return 1;
    }

    // Print the DATA response
    printf("%s", recvbuf);

    // Send the email body
    char *body = "This is the email body.\r\n";
    if (send(sockfd, body, strlen(body), 0) < 0) {
        perror("send");
        return 1;
    }

    // Send the dot to indicate the end of the email body
    char *dot = ".\r\n";
    if (send(sockfd, dot, strlen(dot), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the QUIT response
    if (recv(sockfd, recvbuf, MAX_LINE, 0) < 0) {
        perror("recv");
        return 1;
    }

    // Print the QUIT response
    printf("%s", recvbuf);

    // Close the socket
    close(sockfd);

    return 0;
}