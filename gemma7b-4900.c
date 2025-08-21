//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: genius
#include <stdio.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>

int main()
{
    int sockfd, newsockfd, portno = 8080, clilen;
    struct sockaddr_in serv_addr, cli_addr;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));
    if (sockfd < 0)
    {
        perror("Socket error");
        return 1;
    }

    // Bind the socket
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Bind error");
        return 1;
    }

    // Listen for clients
    listen(sockfd, 5);

    // Client connection loop
    while (1)
    {
        // Accept client connection
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0)
        {
            perror("Accept error");
            continue;
        }

        // Send a welcome message
        write(newsockfd, "Welcome to the server!", 20);

        // Close client connection
        close(newsockfd);
    }

    return 0;
}