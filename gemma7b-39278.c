//Gemma-7B DATASET v1.0 Category: Chat server ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main()
{
    int sockfd, newsockfd, clientfd[MAX_CLIENTS], i, n;
    char msg[1024], username[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Bind the socket to a port
    struct sockaddr_in my_addr;
    my_addr.sin_family = AF_INET;
    my_addr.sin_port = htons(8888);
    if (bind(sockfd, (struct sockaddr *)&my_addr, sizeof(my_addr)) < 0)
    {
        perror("Error binding socket");
        return 1;
    }

    // Listen for clients
    for (i = 0; i < MAX_CLIENTS; i++)
    {
        newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting client");
            continue;
        }

        // Get the client's username
        recv(newsockfd, username, 256, 0);

        // Send a welcome message to the client
        sprintf(msg, "Welcome, %s!", username);
        send(newsockfd, msg, strlen(msg), 0);

        // Close the client connection
        close(newsockfd);
    }

    return 0;
}