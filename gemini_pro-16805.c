//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    // Connect to the SMTP server
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(25);
    if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        return 1;
    }

    // Send the HELO command
    char buf[1024];
    snprintf(buf, sizeof(buf), "HELO localhost\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the response from the SMTP server
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the MAIL FROM command
    snprintf(buf, sizeof(buf), "MAIL FROM: <sender@example.com>\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the response from the SMTP server
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the RCPT TO command
    snprintf(buf, sizeof(buf), "RCPT TO: <recipient@example.com>\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the response from the SMTP server
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the DATA command
    snprintf(buf, sizeof(buf), "DATA\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the response from the SMTP server
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the email body
    snprintf(buf, sizeof(buf), "This is the email body.\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Send the dot to indicate the end of the email body
    snprintf(buf, sizeof(buf), ".\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the response from the SMTP server
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Send the QUIT command
    snprintf(buf, sizeof(buf), "QUIT\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the response from the SMTP server
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return 1;
    }
    printf("%s", buf);

    // Close the socket
    close(sockfd);

    return 0;
}