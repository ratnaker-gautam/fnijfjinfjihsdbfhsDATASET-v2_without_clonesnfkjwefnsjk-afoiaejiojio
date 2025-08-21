//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAXLINE 1024
#define IP_ADDRESS "127.0.0.1"
#define PORT 8080

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    // Set the server address
    struct sockaddr_in serveraddr;
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    serveraddr.sin_addr.s_addr = inet_addr(IP_ADDRESS);

    // Send a message to the server
    char *message = "Hello, world!";
    int len = strlen(message);
    if (sendto(sockfd, message, len, 0, (struct sockaddr *) &serveraddr, sizeof(serveraddr)) < 0) {
        perror("Failed to send message");
        exit(EXIT_FAILURE);
    }

    // Receive a response from the server
    char buffer[MAXLINE];
    socklen_t addrlen = sizeof(serveraddr);
    if (recvfrom(sockfd, buffer, MAXLINE, 0, (struct sockaddr *) &serveraddr, &addrlen) < 0) {
        perror("Failed to receive response");
        exit(EXIT_FAILURE);
    }

    // Print the response from the server
    printf("Response from server: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}