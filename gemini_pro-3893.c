//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: Linus Torvalds
// Linus Torvalds style IMAP client

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 143

int main(int argc, char *argv[])
{
    // Check arguments.
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <server> <username>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Create a socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Connect to the server.
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send the login command.
    char buf[1024];
    snprintf(buf, sizeof(buf), "LOGIN %s\r\n", argv[2]);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response.
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the response.
    printf("%s", buf);

    // Close the socket.
    close(sockfd);

    return EXIT_SUCCESS;
}