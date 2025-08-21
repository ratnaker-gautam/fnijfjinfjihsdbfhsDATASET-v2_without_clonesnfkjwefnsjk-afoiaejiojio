//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>

int main()
{
    int sockfd, newsockfd, portno = 8080, clilen, flag = 0;
    char buffer[1024], filename[256], message[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    struct sockaddr_in servaddr;
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(portno);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, 5);

    // Accept a client connection
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Receive client message
    recv(newsockfd, message, 1024, 0);

    // Check if client is sending a file
    if (message[0] == 'f')
    {
        // Extract file name from message
        char *filenamep = strchr(message, '/');
        if (filenamep)
        {
            strcpy(filename, filenamep + 1);
        }

        // Receive file data
        FILE *fp = fopen(filename, "w");
        if (fp)
        {
            recv(newsockfd, buffer, 1024, 0);
            fprintf(fp, buffer);
            fclose(fp);
        }
    }
    else
    {
        // Client is sending a message
        printf("Client: %s\n", message);
    }

    // Close the client connection
    close(newsockfd);

    // Close the socket
    close(sockfd);

    return 0;
}