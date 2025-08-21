//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in servaddr;
    char sendline[1024], recvline[1024];

    if (argc != 4) {
        printf("Usage: %s <server IP address> <sender email address> <recipient email address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send the HELO command
    sprintf(sendline, "HELO localhost\r\n");
    if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server response
    if ((n = recv(sockfd, recvline, sizeof(recvline), 0)) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", recvline);

    // Send the MAIL FROM command
    sprintf(sendline, "MAIL FROM: <%s>\r\n", argv[2]);
    if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server response
    if ((n = recv(sockfd, recvline, sizeof(recvline), 0)) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", recvline);

    // Send the RCPT TO command
    sprintf(sendline, "RCPT TO: <%s>\r\n", argv[3]);
    if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server response
    if ((n = recv(sockfd, recvline, sizeof(recvline), 0)) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", recvline);

    // Send the DATA command
    sprintf(sendline, "DATA\r\n");
    if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server response
    if ((n = recv(sockfd, recvline, sizeof(recvline), 0)) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", recvline);

    // Send the email message
    sprintf(sendline, "Subject: Test email\r\n");
    if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    sprintf(sendline, "From: <%s>\r\n", argv[2]);
    if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    sprintf(sendline, "To: <%s>\r\n", argv[3]);
    if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    sprintf(sendline, "\r\nThis is a test email\r\n.\r\n");
    if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server response
    if ((n = recv(sockfd, recvline, sizeof(recvline), 0)) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", recvline);

    // Send the QUIT command
    sprintf(sendline, "QUIT\r\n");
    if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    close(sockfd);

    return 0;
}