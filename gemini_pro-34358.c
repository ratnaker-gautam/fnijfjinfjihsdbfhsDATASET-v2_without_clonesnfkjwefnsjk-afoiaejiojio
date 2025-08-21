//GEMINI-pro DATASET v1.0 Category: Networking ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>

// Define the port number
#define PORT 8080

// Main function
int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to the port
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept connections
    struct sockaddr_in cliaddr;
    socklen_t clilen;
    while (1) {
        clilen = sizeof(cliaddr);
        int connfd = accept(sockfd, (struct sockaddr *) &cliaddr, &clilen);
        if (connfd == -1) {
            perror("accept");
            continue;
        }

        // Handle the connection
        char buffer[1024];
        int n;
        while ((n = read(connfd, buffer, sizeof(buffer))) > 0) {
            // Write the data back to the client
            if (write(connfd, buffer, n) == -1) {
                perror("write");
                break;
            }
        }

        // Close the connection
        close(connfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}