//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 5000
#define HOST "localhost"

int main() {
    int sockfd, n, err;
    struct sockaddr_in sock_addr;
    char buf[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    sock_addr.sin_family = AF_INET;
    sock_addr.sin_port = htons(PORT);
    sock_addr.sin_addr.s_addr = inet_addr(HOST);

    err = connect(sockfd, (struct sockaddr *)&sock_addr, sizeof(sock_addr));
    if (err < 0) {
        perror("Error connecting to socket");
        exit(1);
    }

    n = read(sockfd, buf, 1024);
    if (n < 0) {
        perror("Error reading from socket");
        exit(1);
    }

    printf("Received: %s\n", buf);

    write(sockfd, "Hello, world!", 13);
    n = read(sockfd, buf, 1024);
    if (n < 0) {
        perror("Error reading from socket");
        exit(1);
    }

    printf("Received: %s\n", buf);

    close(sockfd);

    return 0;
}