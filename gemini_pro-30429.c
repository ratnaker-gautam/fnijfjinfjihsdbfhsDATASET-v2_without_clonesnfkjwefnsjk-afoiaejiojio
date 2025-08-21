//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Error handling macro
#define handle_error(msg) \
    do { perror(msg); exit(EXIT_FAILURE); } while (0)

int main(int argc, char *argv[]) {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        handle_error("socket");
    }

    // Set up the socket address
    struct sockaddr_in servaddr;
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080);
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) == -1) {
        handle_error("inet_pton");
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        handle_error("connect");
    }

    // Send data to the server
    char *message = "Hello, world!\n";
    if (send(sockfd, message, strlen(message), 0) == -1) {
        handle_error("send");
    }

    // Receive data from the server
    char buffer[1024];
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
        handle_error("recv");
    }

    // Print the received data
    printf("Received: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}