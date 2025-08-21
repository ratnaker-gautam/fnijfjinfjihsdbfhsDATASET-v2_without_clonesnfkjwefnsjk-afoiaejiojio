//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        return 1;
    }

    // Set up the server's address structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind to the port
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        return 1;
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    printf("Server listening on port %d\n", PORT);

    // Accept incoming connections
    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept failed");
            continue;
        }

        // Receive the client's message
        printf("Client connected: %s\n", inet_ntoa(cli_addr.sin_addr));
        bzero(buffer, 256);
        recv(newsockfd, buffer, 255, 0);

        // Send the server's message
        printf("Server message: %s\n", buffer);

        // Close the connection
        close(newsockfd);
    }

    return 0;
}