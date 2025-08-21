//Gemma-7B DATASET v1.0 Category: Appointment Scheduler ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>

#define SERVER_PORT 8080
#define MAX_CLIENTS 10

int main()
{
    int sockfd, newsockfd, client_fd[MAX_CLIENTS], i, port = SERVER_PORT;
    char buffer[1024], client_name[256], msg[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, MAX_CLIENTS);

    // Accept clients
    for (i = 0; i < MAX_CLIENTS; i++)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_fd[i], NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting client");
            continue;
        }

        // Get client name
        recv(newsockfd, client_name, 256, 0);

        // Send welcome message
        sprintf(msg, "Welcome, %s!", client_name);
        send(newsockfd, msg, strlen(msg), 0);

        // Receive client message
        recv(newsockfd, buffer, 1024, 0);

        // Display client message
        printf("Client: %s: %s\n", client_name, buffer);

        // Close client connection
        close(newsockfd);
    }

    return 0;
}