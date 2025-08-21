//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>

#define HOST "localhost"
#define PORT 8080

int main() {
    int sockfd, n, i, status;
    struct sockaddr_in servaddr;
    char buf[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Connect to the server
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = inet_addr(HOST);
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(1);
    }

    // Send a message
    printf("Enter a message: ");
    fgets(buf, 1024, stdin);
    n = send(sockfd, buf, strlen(buf) + 1, 0);
    if (n < 0) {
        perror("send");
        exit(1);
    }

    // Receive a message
    n = recv(sockfd, buf, 1024, 0);
    if (n < 0) {
        perror("recv");
        exit(1);
    }

    // Print the message
    printf("Received message: %s\n", buf);

    // Close the socket
    close(sockfd);

    return 0;
}