//GEMINI-pro DATASET v1.0 Category: Networking ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Function to handle incoming connections
void handle_connection(int sockfd) {
    char buffer[256];
    int n;

    // Receive data from the client
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("recv");
        close(sockfd);
        return;
    }

    // Process the data
    printf("Received data: %s\n", buffer);

    // Send data back to the client
    n = send(sockfd, "Hello, world!", 13, 0);
    if (n < 0) {
        perror("send");
        close(sockfd);
        return;
    }

    // Close the connection
    close(sockfd);
}

int main() {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    struct sockaddr_in serv_addr, cli_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    // Set the port number
    portno = 8080;

    // Bind the socket to the port
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        close(sockfd);
        return 1;
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    // Accept incoming connections
    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept");
            close(sockfd);
            return 1;
        }

        // Handle the connection in a separate thread
        handle_connection(newsockfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}