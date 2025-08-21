//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, retval;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    retval = bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
    if (retval < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    retval = listen(sockfd, 5);
    if (retval < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    clilen = sizeof(cliaddr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
    if (newsockfd < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Read and write data from/to the client
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        retval = read(newsockfd, buffer, sizeof(buffer));
        if (retval < 0) {
            perror("read");
            exit(EXIT_FAILURE);
        } else if (retval == 0) {
            // Client has closed the connection
            break;
        }

        printf("Received from client: %s\n", buffer);
        retval = write(newsockfd, buffer, strlen(buffer));
        if (retval < 0) {
            perror("write");
            exit(EXIT_FAILURE);
        }
    }

    // Close the sockets
    close(newsockfd);
    close(sockfd);

    return 0;
}