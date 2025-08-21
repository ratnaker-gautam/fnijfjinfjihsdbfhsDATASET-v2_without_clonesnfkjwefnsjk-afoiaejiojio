//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SMTP_PORT 25

int main() {
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send the HELO command
    char helo[] = "HELO smtp.example.com\r\n";
    if (send(sockfd, helo, strlen(helo), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server response
    char response[1024];
    int len = recv(sockfd, response, sizeof(response), 0);
    if (len < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the server response
    printf("%s", response);

    // Send the MAIL FROM command
    char mail_from[] = "MAIL FROM: <sender@example.com>\r\n";
    if (send(sockfd, mail_from, strlen(mail_from), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server response
    len = recv(sockfd, response, sizeof(response), 0);
    if (len < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the server response
    printf("%s", response);

    // Send the RCPT TO command
    char rcpt_to[] = "RCPT TO: <recipient@example.com>\r\n";
    if (send(sockfd, rcpt_to, strlen(rcpt_to), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server response
    len = recv(sockfd, response, sizeof(response), 0);
    if (len < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the server response
    printf("%s", response);

    // Send the DATA command
    char data[] = "DATA\r\n";
    if (send(sockfd, data, strlen(data), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server response
    len = recv(sockfd, response, sizeof(response), 0);
    if (len < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the server response
    printf("%s", response);

    // Send the email body
    char body[] = "This is a test email.\r\n.\r\n";
    if (send(sockfd, body, strlen(body), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server response
    len = recv(sockfd, response, sizeof(response), 0);
    if (len < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the server response
    printf("%s", response);

    // Send the QUIT command
    char quit[] = "QUIT\r\n";
    if (send(sockfd, quit, strlen(quit), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    close(sockfd);

    return 0;
}