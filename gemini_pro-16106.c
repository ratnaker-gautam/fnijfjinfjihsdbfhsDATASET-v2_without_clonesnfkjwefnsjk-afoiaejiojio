//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_SIZE 1024

int main() {
    int sockfd, newsockfd, len;
    char buffer[MAX_SIZE];
    struct sockaddr_in servaddr, cliaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Initialize the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen on the socket
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept a connection from a client
    len = sizeof(cliaddr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
    if (newsockfd < 0) {
        perror("accept");
        exit(1);
    }

    // Read data from the client
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        if (read(newsockfd, buffer, MAX_SIZE) <= 0) {
            perror("read");
            exit(1);
        }

        // Print the data received from the client
        printf("Client: %s\n", buffer);

        // Write data to the client
        memset(buffer, 0, sizeof(buffer));
        strcpy(buffer, "Hello from server");
        if (write(newsockfd, buffer, strlen(buffer)) < 0) {
            perror("write");
            exit(1);
        }
    }

    // Close the socket
    close(sockfd);
    close(newsockfd);

    return 0;
}