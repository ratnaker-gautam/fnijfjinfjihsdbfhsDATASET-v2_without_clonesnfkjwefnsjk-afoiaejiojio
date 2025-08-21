//Gemma-7B DATASET v1.0 Category: Networking ; Style: realistic
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>

int main() {
    int sockfd, newsockfd, port, clilen;
    struct sockaddr_in server_addr, client_addr;

    // Define the port number
    port = 8080;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0) {
        perror("Error creating socket");
        return -1;
    }

    // Bind the socket to the port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        return -1;
    }

    // Listen for clients
    listen(sockfd, &clilen);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clilen);
    if (newsockfd < 0) {
        perror("Error accepting client connection");
        return -1;
    }

    // Send a message to the client
    char message[] = "Hello, world!";
    if (send(newsockfd, message, sizeof(message), 0) < 0) {
        perror("Error sending message");
        return -1;
    }

    // Close the client connection
    close(newsockfd);

    // Close the server socket
    close(sockfd);

    return 0;
}