//GEMINI-pro DATASET v1.0 Category: Networking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Initialize the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send data to the server
    char *hello = "Hello, world!";
    if (send(sockfd, hello, strlen(hello), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive data from the server
    char buffer[1024] = {0};
    if (recv(sockfd, buffer, 1024, 0) == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the received data
    printf("%s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}