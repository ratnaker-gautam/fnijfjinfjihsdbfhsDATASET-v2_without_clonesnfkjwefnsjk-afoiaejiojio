//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: real-life
// C Socket Programming Example

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFLEN 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in servaddr;
    char buffer[BUFLEN];

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    // Initialize the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    servaddr.sin_port = htons(PORT);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(1);
    }

    // Send a message to the server
    if (send(sockfd, "Hello, server!", 13, 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive a message from the server
    if (recv(sockfd, buffer, BUFLEN, 0) == -1) {
        perror("recv");
        exit(1);
    }

    // Print the received message
    printf("Received: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}