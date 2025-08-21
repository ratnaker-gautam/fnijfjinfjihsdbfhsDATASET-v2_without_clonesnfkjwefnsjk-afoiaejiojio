//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAXLINE 1024

// Function to handle client requests
void handle_client(int sockfd)
{
    char buffer[MAXLINE];
    int n;

    // Read the request from the client
    n = read(sockfd, buffer, MAXLINE);
    if (n < 0) {
        perror("read");
        return;
    }

    // Process the request
    printf("Received request: %s", buffer);
    int result = atoi(buffer);
    result *= 2;

    // Send the response to the client
    n = write(sockfd, &result, sizeof(result));
    if (n < 0) {
        perror("write");
        return;
    }
}

int main()
{
    int sockfd, newsockfd;
    socklen_t clilen;
    struct sockaddr_in servaddr, cliaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    // Set the socket options
    int opt = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        return -1;
    }

    // Bind the socket to a port
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        return -1;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        return -1;
    }

    // Accept incoming connections and handle them
    while (1) {
        clilen = sizeof(cliaddr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
        if (newsockfd < 0) {
            perror("accept");
            return -1;
        }

        handle_client(newsockfd);
        close(newsockfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}