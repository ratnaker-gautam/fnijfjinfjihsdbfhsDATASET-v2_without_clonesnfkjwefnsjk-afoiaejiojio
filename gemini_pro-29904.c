//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>

#define IMAP_PORT 143

int main() {
    int sockfd, n;
    struct sockaddr_in servaddr;
    char buffer[4096];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(IMAP_PORT);
    if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(1);
    }

    while ((n = read(sockfd, buffer, sizeof(buffer))) > 0) {
        // Process the server response
        if (strncmp(buffer, "* OK", 4) == 0) {
            printf("IMAP server is ready.\n");
        } else if (strncmp(buffer, "* BYE", 4) == 0) {
            printf("IMAP server is closing the connection.\n");
            break;
        } else {
            printf("IMAP server response: %s\n", buffer);
        }

        // Send a command to the server
        printf("Enter an IMAP command: ");
        fgets(buffer, sizeof(buffer), stdin);
        // Trim the trailing newline character
        buffer[strlen(buffer) - 1] = '\0';
        if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
            perror("send");
            exit(1);
        }
    }

    if (n < 0) {
        perror("read");
        exit(1);
    }

    close(sockfd);

    return 0;
}