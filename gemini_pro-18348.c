//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT 25

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <sender> <recipient> <subject> <message>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *sender = argv[1];
    char *recipient = argv[2];
    char *subject = argv[3];
    char *message = argv[4];

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Connect to the SMTP server
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        return EXIT_FAILURE;
    }
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Get the SMTP server's greeting
    char buf[1024];
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("Server greeting: %s", buf);

    // Send the HELO command
    snprintf(buf, sizeof(buf), "HELO %s\r\n", "example.com");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Get the SMTP server's response
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("Server response: %s", buf);

    // Send the MAIL FROM command
    snprintf(buf, sizeof(buf), "MAIL FROM: <%s>\r\n", sender);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Get the SMTP server's response
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("Server response: %s", buf);

    // Send the RCPT TO command
    snprintf(buf, sizeof(buf), "RCPT TO: <%s>\r\n", recipient);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Get the SMTP server's response
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("Server response: %s", buf);

    // Send the DATA command
    snprintf(buf, sizeof(buf), "DATA\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Get the SMTP server's response
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("Server response: %s", buf);

    // Send the email message
    snprintf(buf, sizeof(buf), "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n.\r\n", sender, recipient, subject, message);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Get the SMTP server's response
    if (recv(sockfd, buf, sizeof(buf) - 1, 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("Server response: %s", buf);

    // Send the QUIT command
    snprintf(buf, sizeof(buf), "QUIT\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}