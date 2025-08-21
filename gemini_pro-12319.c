//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: sophisticated
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>
#include <sys/socket.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define PORT 25

int main() {
    struct sockaddr_in server_addr;
    int sockfd;
    char buf[1024];
    char *host = "smtp.example.com";
    char *message = "Hello, world!";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, host, &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        exit(1);
    }

    // Send HELO
    sprintf(buf, "HELO %s\r\n", host);
    if (send(sockfd, buf, strlen(buf), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Receive greeting response
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(1);
    }

    // Send MAIL FROM
    sprintf(buf, "MAIL FROM: <sender@example.com>\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Receive MAIL FROM response
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(1);
    }

    // Send RCPT TO
    sprintf(buf, "RCPT TO: <receiver@example.com>\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Receive RCPT TO response
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(1);
    }

    // Send DATA
    sprintf(buf, "DATA\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Receive DATA response
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(1);
    }

    // Send message body
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Send CRLF
    if (send(sockfd, "\r\n", 2, 0) < 0) {
        perror("send");
        exit(1);
    }

    // Send QUIT
    sprintf(buf, "QUIT\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Receive QUIT response
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(1);
    }

    close(sockfd);
    return 0;
}