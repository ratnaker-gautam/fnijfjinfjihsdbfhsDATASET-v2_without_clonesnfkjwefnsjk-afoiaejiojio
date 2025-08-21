//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_LEN 1024

int main() {
    int sockfd, clientfd;
    struct sockaddr_in servaddr, cliaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Initialize the server address structure
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept an incoming connection
    socklen_t len = sizeof(cliaddr);
    clientfd = accept(sockfd, (struct sockaddr *) &cliaddr, &len);
    if (clientfd == -1) {
        perror("accept");
        exit(1);
    }

    // Read data from the client
    char buffer[MAX_LEN];
    int n;
    while ((n = read(clientfd, buffer, MAX_LEN)) > 0) {
        // Process the data
        printf("Received data: %s", buffer);

        // Write data back to the client
        if (write(clientfd, buffer, n) == -1) {
            perror("write");
            exit(1);
        }
    }

    // Close the connection
    close(clientfd);
    close(sockfd);

    return 0;
}