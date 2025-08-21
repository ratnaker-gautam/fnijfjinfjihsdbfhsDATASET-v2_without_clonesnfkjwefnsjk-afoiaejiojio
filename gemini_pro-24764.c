//GEMINI-pro DATASET v1.0 Category: Networking ; Style: Cyberpunk
// A cyberpunk-style C networking program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 6666 // Hardcoded port number for the Matrix

int main()
{
    // Initialize variables
    int sockfd, newsockfd, port = PORT;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set the socket options
    int optval = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));

    // Bind the socket to the port
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket to port");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("Error listening for incoming connections");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
        perror("Error accepting incoming connection");
        exit(EXIT_FAILURE);
    }

    // Send a welcome message to the client
    strcpy(buffer, "Welcome to the Matrix, netrunner!");
    if (send(newsockfd, buffer, strlen(buffer), 0) < 0) {
        perror("Error sending welcome message to client");
        exit(EXIT_FAILURE);
    }

    // Receive a message from the client in a loop
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        if (recv(newsockfd, buffer, sizeof(buffer), 0) < 0) {
            perror("Error receiving message from client");
            exit(EXIT_FAILURE);
        }

        // Process the message
        printf("Received message from client: %s\n", buffer);
        if (strcmp(buffer, "exit") == 0) {
            break;
        }

        // Send a response message to the client
        strcpy(buffer, "Your message has been received, netrunner!");
        if (send(newsockfd, buffer, strlen(buffer), 0) < 0) {
            perror("Error sending response message to client");
            exit(EXIT_FAILURE);
        }
    }

    // Close the sockets
    close(newsockfd);
    close(sockfd);

    return 0;
}