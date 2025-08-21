//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080

void error(char *msg)
{
    perror(msg);
    exit(1);
}

int main()
{
    int sockfd, newsockfd, clilen;
    char buffer[256];
    struct sockaddr_in serv_addr, cli_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("ERROR opening socket");

    // Set the server address
    bzero((char *)&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error("ERROR on binding");

    // Listen for connections
    listen(sockfd, 5);

    // Accept connections from clients
    while (1)
    {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0)
            error("ERROR on accept");

        // Read the message from the client
        bzero(buffer, 256);
        int n = read(newsockfd, buffer, 255);
        if (n < 0)
            error("ERROR reading from socket");

        // Process the message from the client
        printf("Message from client: %s\n", buffer);
        int amount = atoi(buffer);
        int balance = 1000;

        // Send the response back to the client
        bzero(buffer, 256);
        sprintf(buffer, "%d", balance);
        n = write(newsockfd, buffer, strlen(buffer));
        if (n < 0)
            error("ERROR writing to socket");

        // Close the connection with the client
        close(newsockfd);
    }

    // Close the server socket
    close(sockfd);

    return 0;
}