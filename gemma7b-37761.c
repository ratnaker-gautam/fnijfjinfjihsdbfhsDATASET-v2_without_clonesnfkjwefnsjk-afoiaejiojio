//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, clientfd[MAX_CLIENTS], i, n, pid;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // Bind socket to port 8080
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, MAX_CLIENTS);

    // Accept connections
    for (i = 0; i < MAX_CLIENTS; i++)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        // Create a new process for each client
        pid = fork();

        // If the process is successful, the parent continues to listen for connections
        if (pid == 0)
        {
            // Close the client socket
            close(newsockfd);

            // Get the client's name and message
            n = read(newsockfd, buffer, 1024);
            if (n > 0)
            {
                // Print the client's name and message
                printf("Client: %s\n", client_addr.sin_addr.s_addr);
                printf("Message: %s\n", buffer);
            }

            // Exit the process
            exit(0);
        }
    }

    // Close the server socket
    close(sockfd);

    return 0;
}