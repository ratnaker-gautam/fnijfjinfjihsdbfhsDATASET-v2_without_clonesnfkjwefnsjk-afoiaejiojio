//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: light-weight
// Minimalistic socket programming example in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Initialize the server address
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    char *msg = "Hello, world!";

    // Send the message to the server
    if (send(sockfd, msg, strlen(msg), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    char buf[1024];
    int n = recv(sockfd, buf, sizeof(buf), 0);
    if (n < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the response
    printf("Received: %s\n", buf);

    // Close the socket
    close(sockfd);

    return 0;
}