//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 25
#define MAXLINE 1024

int main(int argc, char *argv[]) {
    int sockfd, portno;
    struct sockaddr_in serv_addr;
    char buffer[MAXLINE];
    char *host;

    if (argc!= 3) {
        fprintf(stderr, "Usage: %s <hostname> <message>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    host = argv[1];

    memset((char *) &serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    portno = htons(PORT);
    serv_addr.sin_port = portno;
    if (inet_pton(AF_INET, host, &serv_addr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid address %s\n", host);
        exit(EXIT_FAILURE);
    }

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(EXIT_FAILURE);
    }

    printf("Connected to SMTP server\n");

    if (send(sockfd, "helo ", 5, 0) < 0) {
        perror("ERROR sending data");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, "mail from:<from@example.com>\r\n", 30, 0) < 0) {
        perror("ERROR sending data");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, "rcpt to:<to@example.com>\r\n", 26, 0) < 0) {
        perror("ERROR sending data");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, "data\r\n", 7, 0) < 0) {
        perror("ERROR sending data");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, "Subject: SMTP Client Test\r\n", 26, 0) < 0) {
        perror("ERROR sending data");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, "To: test@example.com\r\n", 18, 0) < 0) {
        perror("ERROR sending data");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, "From: test@example.com\r\n", 19, 0) < 0) {
        perror("ERROR sending data");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, "Message-ID: <12345@example.com>\r\n", 34, 0) < 0) {
        perror("ERROR sending data");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, "\r\n.", 5, 0) < 0) {
        perror("ERROR sending data");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, "quit\r\n", 8, 0) < 0) {
        perror("ERROR sending data");
        exit(EXIT_FAILURE);
    }

    if (recv(sockfd, buffer, MAXLINE, 0) < 0) {
        perror("ERROR receiving data");
        exit(EXIT_FAILURE);
    }

    printf("SMTP server reply: %s\n", buffer);

    close(sockfd);

    return 0;
}