//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX_CONN 10

int main() {
    int sockfd, newsockfd, port, n, i, client_sockaddr_len, server_addr_len;
    char buffer[1024];
    struct sockaddr_in client_sockaddr, server_addr;

    // Create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, MAX_CONN);

    // Accept a connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_sockaddr, &client_sockaddr_len);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    // Send a message to the client
    n = write(newsockfd, "Hello, world!", 13);
    if (n < 0) {
        perror("Error sending message");
        exit(1);
    }

    // Close the connection
    close(newsockfd);

    return 0;
}