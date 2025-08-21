//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket() failed");
        return EXIT_FAILURE;
    }

    // Set up the server address
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    servaddr.sin_port = htons(PORT);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("connect() failed");
        return EXIT_FAILURE;
    }

    // Send a message to the server
    char *message = "Hello from the client!";
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("send() failed");
        return EXIT_FAILURE;
    }

    // Receive a message from the server
    char buffer[256];
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv() failed");
        return EXIT_FAILURE;
    }

    // Print the message from the server
    printf("Received from the server: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}

// Create a function to send a message to the server
int send_message(int sockfd, char *message) {
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("send() failed");
        return -1;
    }

    return 0;
}

// Create a function to receive a message from the server
int receive_message(int sockfd, char *buffer) {
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv() failed");
        return -1;
    }

    return 0;
}