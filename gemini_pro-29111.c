//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

int main() {
    // Create a socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Bind the socket to an address.
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        return 1;
    }

    // Listen for connections.
    if (listen(sockfd, 5) < 0) {
        perror("Error listening for connections");
        return 1;
    }

    // Accept a connection.
    struct sockaddr_in cli_addr;
    socklen_t clilen = sizeof(cli_addr);
    int newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        return 1;
    }

    // Read the request.
    char buffer[256];
    if (read(newsockfd, buffer, sizeof(buffer)) < 0) {
        perror("Error reading request");
        return 1;
    }

    // Parse the request.
    char *method = strtok(buffer, " ");
    char *path = strtok(NULL, " ");
    char *protocol = strtok(NULL, "\r\n");

    // Create the response.
    char response[] = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Hello, world!</h1>";

    // Send the response.
    if (write(newsockfd, response, strlen(response)) < 0) {
        perror("Error sending response");
        return 1;
    }

    // Close the connection.
    close(newsockfd);
    close(sockfd);

    return 0;
}