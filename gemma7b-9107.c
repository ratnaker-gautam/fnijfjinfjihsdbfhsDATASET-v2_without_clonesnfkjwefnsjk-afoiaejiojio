//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, client_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        printf("Client connected: %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);

        // Send a welcome message to the client
        send(newsockfd, "Welcome to the server!", 20, 0);

        // Receive a message from the client
        recv(newsockfd, buffer, 1024, 0);

        // Print the client's message
        printf("Client message: %s\n", buffer);

        // Send a response to the client
        send(newsockfd, "Hello, client!", 16, 0);

        // Close the connection
        close(newsockfd);
    }

    return 0;
}