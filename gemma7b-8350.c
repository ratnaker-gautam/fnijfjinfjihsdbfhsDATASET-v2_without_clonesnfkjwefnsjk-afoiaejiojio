//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd, pid;
    struct sockaddr_in serv_addr, client_addr;
    char buffer[1024];

    // Bind the socket to the port
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, 5);

    // Accept client connections
    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting client connection");
            continue;
        }

        // Create a new process for each client
        pid = fork();

        // If the process is successful, the parent process can exit
        if (pid == 0)
        {
            // Close the client socket
            close(newsockfd);

            // Read client message
            read(newsockfd, buffer, 1024);

            // Echo back the client message
            write(newsockfd, buffer, strlen(buffer));

            // Exit the process
            exit(0);
        }

        // Close the client socket
        close(newsockfd);
    }

    return 0;
}