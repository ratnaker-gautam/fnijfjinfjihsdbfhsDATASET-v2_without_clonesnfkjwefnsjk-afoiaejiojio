//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    // Check if the socket was created successfully
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    struct sockaddr_in serveraddr;
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(25);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1) {
        perror("connect");
        exit(1);
    }

    // Send the EHLO command
    char ehlo[] = "EHLO localhost\r\n";
    if (send(sockfd, ehlo, strlen(ehlo), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    char buf[1024];
    int n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        exit(1);
    }

    // Print the server's response
    printf("%s\n", buf);

    // Send the MAIL FROM command
    char mailfrom[] = "MAIL FROM: <sender@example.com>\r\n";
    if (send(sockfd, mailfrom, strlen(mailfrom), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        exit(1);
    }

    // Print the server's response
    printf("%s\n", buf);

    // Send the RCPT TO command
    char rcptto[] = "RCPT TO: <recipient@example.com>\r\n";
    if (send(sockfd, rcptto, strlen(rcptto), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        exit(1);
    }

    // Print the server's response
    printf("%s\n", buf);

    // Send the DATA command
    char data[] = "DATA\r\n";
    if (send(sockfd, data, strlen(data), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        exit(1);
    }

    // Print the server's response
    printf("%s\n", buf);

    // Send the email body
    char body[] = "This is the body of the email.\r\n";
    if (send(sockfd, body, strlen(body), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Send the dot to indicate the end of the email
    char dot[] = ".\r\n";
    if (send(sockfd, dot, strlen(dot), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive the server's response
    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n == -1) {
        perror("recv");
        exit(1);
    }

    // Print the server's response
    printf("%s\n", buf);

    // Close the socket
    close(sockfd);

    return 0;
}