//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, client_addr;
    char buffer[MAX_BUFFER_SIZE];

    // Bind socket to a port
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 10);

    // Accept connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    // Receive data from client
    int num_bytes = recv(newsockfd, buffer, MAX_BUFFER_SIZE, 0);
    if (num_bytes < 0) {
        perror("Error receiving data");
        exit(1);
    }

    // Print data received from client
    printf("Data received from client: %s", buffer);

    // Send data back to client
    num_bytes = send(newsockfd, buffer, num_bytes, 0);
    if (num_bytes < 0) {
        perror("Error sending data");
        exit(1);
    }

    // Close connection
    close(newsockfd);

    return 0;
}