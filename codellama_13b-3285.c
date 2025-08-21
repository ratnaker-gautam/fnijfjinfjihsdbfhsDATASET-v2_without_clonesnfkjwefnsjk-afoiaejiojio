//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 80
#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    char buf[BUFSIZE];
    struct sockaddr_in servaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Initialize the server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = INADDR_ANY;

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(1);
    }

    // Send a message to the server
    if (send(sockfd, "Hello, World!", strlen("Hello, World!"), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive a message from the server
    if (recv(sockfd, buf, BUFSIZE, 0) == -1) {
        perror("recv");
        exit(1);
    }

    // Print the received message
    printf("Received: %s\n", buf);

    // Close the socket
    close(sockfd);

    return 0;
}