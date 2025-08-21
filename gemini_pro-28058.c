//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

// Define the port number we'll be listening on
#define PORT 8080

int main() {
    // Create a socket. This is a low-level network communication endpoint.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set up the socket address structure. This tells the socket what IP address and port to listen on.
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;  // Use the IPv4 address family
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);  // Listen on all available interfaces
    servaddr.sin_port = htons(PORT);  // Listen on port PORT

    // Bind the socket to the address. This tells the operating system which IP address and port the socket should be associated with.
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Set the socket to listen for incoming connections.
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept an incoming connection.
    int connfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
    if (connfd == -1) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Read data from the client.
    char buffer[1024];
    int n = read(connfd, buffer, sizeof(buffer));
    if (n == -1) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Write data back to the client.
    n = write(connfd, buffer, n);
    if (n == -1) {
        perror("write");
        return EXIT_FAILURE;
    }

    // Close the connection.
    close(connfd);

    // Close the socket.
    close(sockfd);

    return EXIT_SUCCESS;
}