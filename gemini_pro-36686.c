//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
    // Step 1: Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Error creating socket");
        return EXIT_FAILURE;
    }

    // Step 2: Set up the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Step 3: Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error connecting to server");
        return EXIT_FAILURE;
    }

    // Step 4: Send a message to the server
    const char *message = "Hello, world!";
    if (send(sockfd, message, strlen(message), 0) == -1) {
        perror("Error sending message");
        return EXIT_FAILURE;
    }

    // Step 5: Receive a response from the server
    char buffer[MAX_BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, MAX_BUFFER_SIZE, 0) == -1) {
        perror("Error receiving response");
        return EXIT_FAILURE;
    }

    // Step 6: Print the response
    printf("Received response: %s\n", buffer);

    // Step 7: Close the socket
    if (close(sockfd) == -1) {
        perror("Error closing socket");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}