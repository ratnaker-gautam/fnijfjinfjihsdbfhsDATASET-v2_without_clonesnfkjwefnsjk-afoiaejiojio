//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

#define MAX_CONNECTIONS 10
#define MAX_BUFFER_SIZE 1024

// Function to handle incoming connections
void handle_connection(int sockfd) {
    // Initialize variables
    char buffer[MAX_BUFFER_SIZE];
    int n;

    // Receive data from the client
    n = recv(sockfd, buffer, MAX_BUFFER_SIZE, 0);
    if (n < 0) {
        perror("Error receiving data");
        return;
    }

    // Check if the data is valid
    if (strcmp(buffer, "Hello, world!") != 0) {
        // The data is not valid, so we close the connection
        close(sockfd);
        return;
    }

    // Send a response to the client
    n = send(sockfd, "Hello, client!", strlen("Hello, client!"), 0);
    if (n < 0) {
        perror("Error sending data");
        return;
    }

    // Close the connection
    close(sockfd);
}

// Main function
int main() {
    // Initialize variables
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    struct sockaddr_in serv_addr, cli_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        return -1;
    }

    // Set the port number
    portno = 5000;

    // Set the server address
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        return -1;
    }

    // Listen for incoming connections
    if (listen(sockfd, MAX_CONNECTIONS) < 0) {
        perror("Error listening for connections");
        return -1;
    }

    // Accept incoming connections
    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("Error accepting connection");
            return -1;
        }

        // Handle the connection
        handle_connection(newsockfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}