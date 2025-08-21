//Code Llama-13B DATASET v1.0 Category: Networking ; Style: statistical
/*
 * A simple C network programming example that sends and receives
 * data over a socket.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080
#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, pid;
    socklen_t clilen;
    char buffer[BUFSIZE];
    struct sockaddr_in server_addr, client_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        exit(1);
    }

    // Set the socket to allow multiple connections
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int)) < 0) {
        perror("Error setting socket options");
        exit(1);
    }

    // Set up the server address
    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("Error listening for connections");
        exit(1);
    }

    // Accept incoming connections
    clilen = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &client_addr, &clilen);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    // Receive data from the client
    int n = read(newsockfd, buffer, BUFSIZE);
    if (n < 0) {
        perror("Error reading from socket");
        exit(1);
    }

    // Print the received data
    printf("Received: %s\n", buffer);

    // Send a response back to the client
    char response[] = "Hello, client!";
    if (write(newsockfd, response, strlen(response)) < 0) {
        perror("Error writing to socket");
        exit(1);
    }

    // Close the socket
    close(sockfd);
    close(newsockfd);

    return 0;
}