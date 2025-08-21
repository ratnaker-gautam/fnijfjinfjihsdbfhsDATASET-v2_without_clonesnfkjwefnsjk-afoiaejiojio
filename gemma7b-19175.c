//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: protected
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/stat.h>

#define MAX_CLIENTS 10

int main()
{
    int sockfd, newsockfd, clientfd[MAX_CLIENTS], i, n, socklen = sizeof(struct sockaddr);
    char buffer[1024], username[256], filename[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Listen for clients
    listen(sockfd, MAX_CLIENTS);

    // Accept clients
    for (i = 0; i < MAX_CLIENTS; i++)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&clientfd[i], &socklen);
        if (newsockfd < 0)
        {
            perror("Error accepting client");
            continue;
        }

        // Get client username and file name
        recv(newsockfd, username, 256, 0);
        recv(newsockfd, filename, 256, 0);

        // Check if file exists
        if (stat(filename, NULL) == 0)
        {
            // Send file data
            FILE *file = fopen(filename, "rb");
            while ((n = fread(buffer, 1, 1024, file)) > 0)
            {
                send(newsockfd, buffer, n, 0);
            }
            fclose(file);
        }
        else
        {
            // Send error message
            send(newsockfd, "Error: file not found", 256, 0);
        }

        // Close client connection
        close(newsockfd);
    }

    // Close server socket
    close(sockfd);

    return 0;
}