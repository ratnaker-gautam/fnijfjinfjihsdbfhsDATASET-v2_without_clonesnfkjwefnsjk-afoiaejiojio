//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFF_SIZE 1024

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[BUFF_SIZE];
    
    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }
    
    // Set server address
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    
    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr,
             sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }
    
    // Listen for incoming connections
    listen(sockfd, 5);
    
    // Accept incoming connections
    clilen = sizeof(cli_addr);
    while (1) {
        newsockfd = accept(sockfd,
                           (struct sockaddr *) &cli_addr,
                           &clilen);
        if (newsockfd < 0) {
            perror("Error accepting connection");
            exit(EXIT_FAILURE);
        }
        
        // Read the message from the client
        bzero(buffer, BUFF_SIZE);
        int n = read(newsockfd, buffer, BUFF_SIZE - 1);
        if (n < 0) {
            perror("Error reading from socket");
            exit(EXIT_FAILURE);
        }
        
        // Process the message
        printf("Message received: %s\n", buffer);
        
        // Send a response to the client
        bzero(buffer, BUFF_SIZE);
        strcpy(buffer, "ACK");
        n = write(newsockfd, buffer, strlen(buffer));
        if (n < 0) {
            perror("Error writing to socket");
            exit(EXIT_FAILURE);
        }
        
        // Close the connection
        close(newsockfd);
    }
    
    // Close the main socket
    close(sockfd);
    
    return 0;
}