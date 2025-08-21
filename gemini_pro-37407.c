//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Define the server's address and port
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8000);
    server_address.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Create a TCP socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Send a message to the server
    char *message = "Hello, world!";
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive a response from the server
    char buffer[1024];
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Print the response from the server
    printf("The server responded with: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}