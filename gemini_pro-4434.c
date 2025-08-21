//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the port number for the server
#define PORT 8080

// Create a socket for communication
int create_socket() {
    int sockfd;
    
    // Create a socket using the socket() function
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }
    
    return sockfd;
}

// Bind the socket to a specific address and port
void bind_socket(int sockfd) {
    struct sockaddr_in servaddr;
    
    // Initialize the sockaddr_in structure
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);
    
    // Bind the socket to the address and port using the bind() function
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }
}

// Listen on the socket for incoming connections
void listen_socket(int sockfd) {
    // Listen on the socket using the listen() function
    if (listen(sockfd, 5) == -1) {
        perror("Error listening on socket");
        exit(EXIT_FAILURE);
    }
}

// Accept incoming connections from clients
int accept_connection(int sockfd) {
    int newsockfd;
    struct sockaddr_in cliaddr;
    socklen_t clilen = sizeof(cliaddr);
    
    // Accept a new connection using the accept() function
    newsockfd = accept(sockfd, (struct sockaddr *) &cliaddr, &clilen);
    if (newsockfd == -1) {
        perror("Error accepting connection");
        exit(EXIT_FAILURE);
    }
    
    return newsockfd;
}

// Read data from a client socket
void read_data(int sockfd) {
    char buffer[1024];
    int n;
    
    // Read data from the client using the read() function
    n = read(sockfd, buffer, sizeof(buffer));
    if (n == -1) {
        perror("Error reading from socket");
        exit(EXIT_FAILURE);
    }
    
    // Print the data received from the client
    printf("Received: %s", buffer);
}

// Write data to a client socket
void write_data(int sockfd) {
    char *message = "Hello from the server!";
    int n;
    
    // Write data to the client using the write() function
    n = write(sockfd, message, strlen(message));
    if (n == -1) {
        perror("Error writing to socket");
        exit(EXIT_FAILURE);
    }
}

// Close the socket
void close_socket(int sockfd) {
    // Close the socket using the close() function
    close(sockfd);
}

// Main function
int main() {
    int sockfd, newsockfd;
    
    // Create a socket
    sockfd = create_socket();
    
    // Bind the socket to an address and port
    bind_socket(sockfd);
    
    // Listen on the socket for incoming connections
    listen_socket(sockfd);
    
    // Accept an incoming connection from a client
    newsockfd = accept_connection(sockfd);
    
    // Read data from the client
    read_data(newsockfd);
    
    // Write data to the client
    write_data(newsockfd);
    
    // Close the socket
    close_socket(sockfd);
    close_socket(newsockfd);
    
    return 0;
}