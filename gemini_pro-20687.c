//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT 25

int main(int argc, char **argv) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s <server> <from> <to>\n", argv[0]);
        return 1;
    }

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
    servaddr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        close(sockfd);
        return 1;
    }
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        close(sockfd);
        return 1;
    }

    // Send the HELO command
    char buf[1024];
    sprintf(buf, "HELO %s\r\n", argv[1]);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        close(sockfd);
        return 1;
    }

    // Receive the server response
    memset(buf, 0, sizeof(buf));
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        close(sockfd);
        return 1;
    }

    // Send the MAIL FROM command
    sprintf(buf, "MAIL FROM: <%s>\r\n", argv[2]);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        close(sockfd);
        return 1;
    }

    // Receive the server response
    memset(buf, 0, sizeof(buf));
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        close(sockfd);
        return 1;
    }

    // Send the RCPT TO command
    sprintf(buf, "RCPT TO: <%s>\r\n", argv[3]);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        close(sockfd);
        return 1;
    }

    // Receive the server response
    memset(buf, 0, sizeof(buf));
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        close(sockfd);
        return 1;
    }

    // Send the DATA command
    if (send(sockfd, "DATA\r\n", 6, 0) == -1) {
        perror("send");
        close(sockfd);
        return 1;
    }

    // Receive the server response
    memset(buf, 0, sizeof(buf));
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        close(sockfd);
        return 1;
    }

    // Send the email body
    sprintf(buf, "Subject: Test Email\r\n\r\nThis is a test email.\r\n.\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        close(sockfd);
        return 1;
    }

    // Receive the server response
    memset(buf, 0, sizeof(buf));
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        close(sockfd);
        return 1;
    }

    // Send the QUIT command
    if (send(sockfd, "QUIT\r\n", 6, 0) == -1) {
        perror("send");
        close(sockfd);
        return 1;
    }

    // Receive the server response
    memset(buf, 0, sizeof(buf));
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        close(sockfd);
        return 1;
    }

    // Close the socket
    close(sockfd);

    return 0;
}