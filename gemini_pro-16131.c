//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#define IMAP_PORT 143

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <server_address> <username>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *server_address = argv[1];
    char *username = argv[2];

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(IMAP_PORT);
    if (inet_pton(AF_INET, server_address, &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    char buf[1024];
    int n;

    // Read the welcome message
    n = read(sockfd, buf, sizeof(buf));
    if (n == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }
    printf("%s", buf);

    // Send the login command
    sprintf(buf, "LOGIN %s\r\n", username);
    n = write(sockfd, buf, strlen(buf));
    if (n == -1) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    // Read the login response
    n = read(sockfd, buf, sizeof(buf));
    if (n == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }
    printf("%s", buf);

    // Send the list command
    sprintf(buf, "LIST \"\"\r\n");
    n = write(sockfd, buf, strlen(buf));
    if (n == -1) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    // Read the list response
    while ((n = read(sockfd, buf, sizeof(buf))) > 0) {
        printf("%s", buf);
    }
    if (n == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Send the logout command
    sprintf(buf, "LOGOUT\r\n");
    n = write(sockfd, buf, strlen(buf));
    if (n == -1) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    // Read the logout response
    n = read(sockfd, buf, sizeof(buf));
    if (n == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }
    printf("%s", buf);

    close(sockfd);
    return 0;
}