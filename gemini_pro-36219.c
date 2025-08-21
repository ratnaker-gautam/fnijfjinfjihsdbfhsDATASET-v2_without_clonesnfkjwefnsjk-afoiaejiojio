//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

// Function to handle client connections
int handle_client(int sockfd) {
    char buffer[256];

    // Read message from client
    int n = read(sockfd, buffer, sizeof(buffer));
    if (n < 0) {
        perror("read");
        return -1;
    } else if (n == 0) {
        printf("Client disconnected\n");
        return -1;
    }

    // Process message from client
    printf("Message from client: %s\n", buffer);

    // Send message to client
    char *msg = "Hello from server!";
    if (write(sockfd, msg, strlen(msg)) < 0) {
        perror("write");
        return -1;
    }

    return 0;
}

// Function to create and bind a socket
int create_server_socket() {
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    // Set socket options
    int opt = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        return -1;
    }

    // Bind the socket to the specified address and port
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        return -1;
    }

    return sockfd;
}

// Main function
int main() {
    int sockfd, newsockfd;
    struct sockaddr_in cliaddr;

    // Create a server socket
    sockfd = create_server_socket();
    if (sockfd < 0) {
        fprintf(stderr, "Error creating server socket\n");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept incoming connections
    while (1) {
        socklen_t len = sizeof(cliaddr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cliaddr, &len);
        if (newsockfd < 0) {
            perror("accept");
            return EXIT_FAILURE;
        }

        // Handle client connection
        if (handle_client(newsockfd) < 0) {
            close(newsockfd);
        }
    }

    // Close the server socket
    close(sockfd);

    return EXIT_SUCCESS;
}