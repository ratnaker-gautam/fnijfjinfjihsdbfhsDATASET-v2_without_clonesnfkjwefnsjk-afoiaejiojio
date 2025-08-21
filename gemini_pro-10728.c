//GEMINI-pro DATASET v1.0 Category: Networking ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define BUFSIZE 1024

int main()
{
    int sockfd, newsockfd, portno, n;
    char buffer[BUFSIZE];
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;

    // Create a new socket for the server
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Set up the server address
    portno = PORT;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    // Accept incoming connections
    clilen = sizeof(cli_addr);
    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        // Read the data from the client
        memset(buffer, 0, BUFSIZE);
        n = read(newsockfd, buffer, BUFSIZE);
        if (n < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }

        // Print the data from the client
        printf("Client: %s\n", buffer);

        // Write the data back to the client
        n = write(newsockfd, buffer, n);
        if (n < 0) {
            perror("ERROR writing to socket");
            exit(1);
        }

        // Close the connection with the client
        close(newsockfd);
    }

    // Close the server socket
    close(sockfd);

    return 0;
}