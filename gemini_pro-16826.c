//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

// Define the colors for the terminal output
#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"
#define MAGENTA "\033[0;35m"
#define CYAN "\033[0;36m"
#define RESET "\033[0m"

// Define the port number
#define PORT 8080

// Main function
int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        return EXIT_FAILURE;
    }

    // Define the server address
    struct sockaddr_in servaddr;
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("Error connecting to server");
        return EXIT_FAILURE;
    }

    // Send a message to the server
    char *message = "Hello from client!";
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("Error sending message");
        return EXIT_FAILURE;
    }

    // Receive a message from the server
    char buffer[1024] = {0};
    if (recv(sockfd, buffer, 1024, 0) < 0) {
        perror("Error receiving message");
        return EXIT_FAILURE;
    }

    // Print the message from the server
    printf("%s\n", buffer);

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}