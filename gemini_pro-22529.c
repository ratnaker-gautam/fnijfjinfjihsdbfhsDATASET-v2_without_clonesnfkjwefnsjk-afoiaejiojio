//GEMINI-pro DATASET v1.0 Category: File handling ; Style: distributed
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define PORT 8080
#define MAX_MSG_SIZE 1024

int main() {
    int sockfd, newsockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_MSG_SIZE];

    // Open a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        return 1;
    }

    // Set up the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        return 1;
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    // Accept incoming connections
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        return 1;
    }

    // Read the file name from the client
    int n = read(newsockfd, buffer, MAX_MSG_SIZE);
    if (n < 0) {
        perror("Error reading file name");
        return 1;
    }
    buffer[n] = '\0';

    // Open the file
    FILE *fp = fopen(buffer, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    // Send the contents of the file to the client
    while ((n = fread(buffer, 1, MAX_MSG_SIZE, fp)) > 0) {
        if (write(newsockfd, buffer, n) < 0) {
            perror("Error sending file");
            return 1;
        }
    }

    // Close the file
    fclose(fp);

    // Close the socket
    close(newsockfd);
    close(sockfd);

    return 0;
}