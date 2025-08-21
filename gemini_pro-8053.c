//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define IP_ADDRESS "127.0.0.1"

int main() {
    int sockfd, newsockfd, client_len;
    char buffer[256];
    struct sockaddr_in server_addr, client_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR: socket()");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(IP_ADDRESS);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR: bind()");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("ERROR: listen()");
        exit(1);
    }

    // Accept an incoming connection
    client_len = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &client_addr, &client_len);
    if (newsockfd < 0) {
        perror("ERROR: accept()");
        exit(1);
    }

    // Read data from the client
    bzero(buffer, 256);
    if (read(newsockfd, buffer, 255) < 0) {
        perror("ERROR: read()");
        exit(1);
    }

    // Process the data
    printf("Received: %s", buffer);

    // Send data back to the client
    bzero(buffer, 256);
    strcpy(buffer, "Hello from the server!");
    if (write(newsockfd, buffer, strlen(buffer)) < 0) {
        perror("ERROR: write()");
        exit(1);
    }

    // Close the connection
    close(newsockfd);
    close(sockfd);

    return 0;
}