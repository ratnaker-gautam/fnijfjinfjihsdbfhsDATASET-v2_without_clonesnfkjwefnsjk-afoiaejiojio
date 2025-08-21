//GEMINI-pro DATASET v1.0 Category: Networking ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAXLINE 1024
#define PORT 5000

int main() {
    int sockfd, newsockfd, n;
    char buffer[MAXLINE];
    struct sockaddr_in servaddr, cliaddr;
    socklen_t len;

    // Creating a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Unable to create socket");
        exit(EXIT_FAILURE);
    }

    // Configuring the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    // Binding the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("Unable to bind socket to the server address");
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("Unable to listen for incoming connections");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);

    // Accepting an incoming connection
    len = sizeof(cliaddr);
    if ((newsockfd = accept(sockfd, (struct sockaddr *) &cliaddr, &len)) < 0) {
        perror("Unable to accept incoming connection");
        exit(EXIT_FAILURE);
    }

    printf("Connected to client: %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

    // Reading data from the client
    while ((n = read(newsockfd, buffer, MAXLINE)) > 0) {
        // Writing data back to the client
        if (write(newsockfd, buffer, n) < 0) {
            perror("Unable to write data back to the client");
            exit(EXIT_FAILURE);
        }
    }

    // Closing the connection
    if (close(newsockfd) < 0) {
        perror("Unable to close the connection");
        exit(EXIT_FAILURE);
    }

    // Closing the server socket
    if (close(sockfd) < 0) {
        perror("Unable to close the server socket");
        exit(EXIT_FAILURE);
    }

    return 0;
}