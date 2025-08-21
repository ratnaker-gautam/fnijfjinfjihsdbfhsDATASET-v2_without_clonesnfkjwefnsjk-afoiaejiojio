//Code Llama-13B DATASET v1.0 Category: Building a FTP Client ; Style: unmistakable
/*
 * Building a FTP Client in C
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 21
#define BUFSIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd, n;
    char buffer[BUFSIZE];
    struct sockaddr_in serv_addr;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
        exit(1);
    }

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        error("Error opening socket");

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, argv[1], &serv_addr.sin_addr) <= 0)
        error("Invalid server address");

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
        error("Connection failed");

    while (1) {
        printf("Enter a command: ");
        fgets(buffer, BUFSIZE, stdin);

        if (send(sockfd, buffer, strlen(buffer), 0) < 0)
            error("Error sending command");

        if (recv(sockfd, buffer, BUFSIZE, 0) < 0)
            error("Error receiving response");

        printf("%s", buffer);
    }

    close(sockfd);
    return 0;
}