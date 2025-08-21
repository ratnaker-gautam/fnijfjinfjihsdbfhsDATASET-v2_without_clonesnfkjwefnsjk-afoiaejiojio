//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

#define PORT 8888
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, port, clientlen, flag = 0;
    struct sockaddr_in servaddr, clientaddr;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind to port
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, &clientlen);

    // Loop to handle clients
    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&clientaddr, (int *) &clientlen);

        if (newsockfd < 0)
        {
            perror("Error accepting client");
            continue;
        }

        // Send a welcome message
        char message[] = "Welcome to the port scanner!";
        write(newsockfd, message, sizeof(message));

        // Receive data from client
        char buffer[BUFFER_SIZE];
        int bytesRead = read(newsockfd, buffer, BUFFER_SIZE);

        // Check if client has sent data
        if (bytesRead > 0)
        {
            // Print client data
            printf("Client: %s\n", buffer);

            // Send a response
            char response[] = "Received!";
            write(newsockfd, response, sizeof(response));
        }

        // Close client connection
        close(newsockfd);
    }

    return 0;
}