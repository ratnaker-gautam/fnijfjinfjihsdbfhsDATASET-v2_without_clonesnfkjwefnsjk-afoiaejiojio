//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define the port number for the server
#define PORT 8080

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        return EXIT_FAILURE;
    }

    // Set the socket options
    int opt = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) < 0) {
        perror("Error setting socket options");
        return EXIT_FAILURE;
    }

    // Bind the socket to the port
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket to port");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("Error listening for incoming connections");
        return EXIT_FAILURE;
    }

    // Accept an incoming connection
    int newsockfd;
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    if ((newsockfd = accept(sockfd, (struct sockaddr *) &client_addr, &client_addr_len)) < 0) {
        perror("Error accepting incoming connection");
        return EXIT_FAILURE;
    }

    // Receive a message from the client
    char buffer[256];
    memset(buffer, 0, sizeof(buffer));
    int n = read(newsockfd, buffer, sizeof(buffer));
    if (n < 0) {
        perror("Error receiving message from client");
        return EXIT_FAILURE;
    }

    // Print the message from the client
    printf("Message from client: %s\n", buffer);

    // Send a message back to the client
    char *message = "Hello from the server!";
    if (write(newsockfd, message, strlen(message)) < 0) {
        perror("Error sending message to client");
        return EXIT_FAILURE;
    }

    // Close the connection with the client
    close(newsockfd);

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}