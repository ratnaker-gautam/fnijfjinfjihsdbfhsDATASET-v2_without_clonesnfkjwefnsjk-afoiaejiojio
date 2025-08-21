//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SMTP_SERVER "mail.example.com"
#define SMTP_PORT 25

int main() {
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SMTP_PORT);
    servaddr.sin_addr.s_addr = inet_addr(SMTP_SERVER);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Send the HELO command
    char *helo = "HELO example.com\r\n";
    if (send(sockfd, helo, strlen(helo), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server response
    char resp[1024];
    if (recv(sockfd, resp, sizeof(resp), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", resp);

    // Send the MAIL FROM command
    char *mail_from = "MAIL FROM: <from@example.com>\r\n";
    if (send(sockfd, mail_from, strlen(mail_from), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server response
    if (recv(sockfd, resp, sizeof(resp), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", resp);

    // Send the RCPT TO command
    char *rcpt_to = "RCPT TO: <to@example.com>\r\n";
    if (send(sockfd, rcpt_to, strlen(rcpt_to), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server response
    if (recv(sockfd, resp, sizeof(resp), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", resp);

    // Send the DATA command
    char *data = "DATA\r\n";
    if (send(sockfd, data, strlen(data), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server response
    if (recv(sockfd, resp, sizeof(resp), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", resp);

    // Send the email body
    char *body = "This is the email body.\r\n";
    if (send(sockfd, body, strlen(body), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Send the CRLF to end the email
    char *crlf = "\r\n";
    if (send(sockfd, crlf, strlen(crlf), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server response
    if (recv(sockfd, resp, sizeof(resp), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", resp);

    // Send the QUIT command
    char *quit = "QUIT\r\n";
    if (send(sockfd, quit, strlen(quit), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the server response
    if (recv(sockfd, resp, sizeof(resp), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }
    printf("%s", resp);

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}