//GEMINI-pro DATASET v1.0 Category: Networking ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAXLINE 1024

// Function to handle client requests
void handle_client(int sockfd) {
    char buffer[MAXLINE];
    int n;

    // Read the request from the client
    n = read(sockfd, buffer, MAXLINE);
    if (n < 0) {
        perror("Read error");
        exit(1);
    }

    // Parse the request
    char *request = strtok(buffer, " ");
    char *path = strtok(NULL, " ");

    // Check if the request is valid
    if (strcmp(request, "GET") != 0) {
        printf("Invalid request: %s\n", request);
        exit(1);
    }

    // Open the file
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        printf("File not found: %s\n", path);
        exit(1);
    }

    // Send the file contents to the client
    while ((n = fread(buffer, 1, MAXLINE, file)) > 0) {
        if (send(sockfd, buffer, n, 0) < 0) {
            perror("Send error");
            exit(1);
        }
    }

    // Close the file
    fclose(file);
}

int main() {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    struct sockaddr_in serv_addr, cli_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation error");
        exit(1);
    }

    // Set the socket options
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int));

    // Bind the socket to the port
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Bind error");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    // Accept incoming connections
    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("Accept error");
            exit(1);
        }

        // Handle the client request
        handle_client(newsockfd);

        // Close the connection
        close(newsockfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}