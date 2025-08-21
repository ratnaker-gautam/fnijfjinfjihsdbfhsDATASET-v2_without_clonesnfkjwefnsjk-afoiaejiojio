//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 5000
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, portno, n;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("ERROR opening socket");
        exit(1);
    }

    // Set up the server address
    bzero((char *)&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    // Accept a connection from a client
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0)
    {
        perror("ERROR on accept");
        exit(1);
    }

    // Romeo and Juliet communication
    while (1)
    {
        // Romeo speaks first
        bzero(buffer, BUFFER_SIZE);
        printf("Romeo: ");
        fgets(buffer, BUFFER_SIZE, stdin);
        n = write(newsockfd, buffer, strlen(buffer));
        if (n < 0)
        {
            perror("ERROR writing to socket");
            exit(1);
        }

        // Juliet responds
        bzero(buffer, BUFFER_SIZE);
        n = read(newsockfd, buffer, BUFFER_SIZE);
        if (n < 0)
        {
            perror("ERROR reading from socket");
            exit(1);
        }
        printf("Juliet: %s", buffer);

        // Check if Romeo or Juliet wants to end the conversation
        if (strcmp(buffer, "exit\n") == 0 || strcmp(buffer, "Exit\n") == 0)
        {
            break;
        }
    }

    // Close the sockets
    close(newsockfd);
    close(sockfd);

    return 0;
}