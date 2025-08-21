//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <netdb.h>

#define IMAP_PORT 143

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <hostname> <username>\n", argv[0]);
        return -1;
    }

    struct sockaddr_in server_addr;
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);
    server_addr.sin_port = htons(IMAP_PORT);

    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return -1;
    }

    char buffer[1024];

    // Receive the greeting message
    if (recv(sockfd, buffer, sizeof(buffer), 0) <= 0) {
        perror("recv");
        return -1;
    }

    // Send the login command
    snprintf(buffer, sizeof(buffer), "LOGIN %s\n", argv[2]);
    if (send(sockfd, buffer, strlen(buffer), 0) <= 0) {
        perror("send");
        return -1;
    }

    // Receive the login response
    if (recv(sockfd, buffer, sizeof(buffer), 0) <= 0) {
        perror("recv");
        return -1;
    }

    // Send the list command
    if (send(sockfd, "LIST \"\"\n", strlen("LIST \"\"\n"), 0) <= 0) {
        perror("send");
        return -1;
    }

    // Receive the list response
    while (recv(sockfd, buffer, sizeof(buffer), 0) > 0) {
        printf("%s", buffer);
    }

    // Send the logout command
    if (send(sockfd, "LOGOUT\n", strlen("LOGOUT\n"), 0) <= 0) {
        perror("send");
        return -1;
    }

    // Close the socket
    close(sockfd);

    return 0;
}