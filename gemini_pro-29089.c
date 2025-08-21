//GEMINI-pro DATASET v1.0 Category: Networking ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAXLINE 1024

// Function to handle connections from clients
void handle_connection(int sockfd) {
    char buffer[MAXLINE];
    int n;
    // Read the request from the client
    n = read(sockfd, buffer, MAXLINE);
    if (n < 0) {
        perror("Error reading from socket");
        close(sockfd);
        return;
    }
    // Process the request and generate a response
    char response[MAXLINE];
    sprintf(response, "HTTP/1.1 200 OK\nContent-Type: text/plain\nContent-Length: %ld\n\nHello, world!", strlen(response));
    // Send the response to the client
    n = write(sockfd, response, strlen(response));
    if (n < 0) {
        perror("Error writing to socket");
        close(sockfd);
        return;
    }
    // Close the connection
    close(sockfd);
}

// Main function
int main() {
    int sockfd, newsockfd, opt = 1;
    struct sockaddr_in servaddr, cliaddr;
    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }
    // Set socket options
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("Error setting socket options");
        exit(EXIT_FAILURE);
    }
    // Initialize the server address structure
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);
    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }
    // Listen for connections
    if (listen(sockfd, 5) < 0) {
        perror("Error listening for connections");
        exit(EXIT_FAILURE);
    }
    printf("Server is listening on port %d\n", PORT);
    while (1) {
        socklen_t len = sizeof(cliaddr);
        // Accept a connection from a client
        newsockfd = accept(sockfd, (struct sockaddr *) &cliaddr, &len);
        if (newsockfd < 0) {
            perror("Error accepting connection");
            continue;
        }
        // Handle the connection in a separate thread
        pthread_t thread;
        pthread_create(&thread, NULL, handle_connection, (void *) newsockfd);
    }
    // Close the socket
    close(sockfd);
    return 0;
}