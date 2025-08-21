//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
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

    // Connect to the SMTP server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send the HELO command
    char helo_cmd[] = "HELO localhost\r\n";
    if (send(sockfd, helo_cmd, strlen(helo_cmd), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server's response
    char buf[1024];
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the server's response
    printf("%s", buf);

    // Send the MAIL FROM command
    char mail_from_cmd[] = "MAIL FROM: <sender@localhost>\r\n";
    if (send(sockfd, mail_from_cmd, strlen(mail_from_cmd), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server's response
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the server's response
    printf("%s", buf);

    // Send the RCPT TO command
    char rcpt_to_cmd[] = "RCPT TO: <receiver@localhost>\r\n";
    if (send(sockfd, rcpt_to_cmd, strlen(rcpt_to_cmd), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server's response
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the server's response
    printf("%s", buf);

    // Send the DATA command
    char data_cmd[] = "DATA\r\n";
    if (send(sockfd, data_cmd, strlen(data_cmd), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server's response
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the server's response
    printf("%s", buf);

    // Send the email body
    char email_body[] = "Hello world!\n\nThis is an email sent from a simple SMTP client in C.\n\nRegards,\nThe SMTP client";
    if (send(sockfd, email_body, strlen(email_body), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Send the dot command to terminate the email body
    char dot_cmd[] = ".\r\n";
    if (send(sockfd, dot_cmd, strlen(dot_cmd), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server's response
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the server's response
    printf("%s", buf);

    // Send the QUIT command
    char quit_cmd[] = "QUIT\r\n";
    if (send(sockfd, quit_cmd, strlen(quit_cmd), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server's response
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the server's response
    printf("%s", buf);

    // Close the socket
    close(sockfd);

    return 0;
}