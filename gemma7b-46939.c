//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/wait.h>

#define MAX_CLIENTS 10

int main()
{
    int sockfd, newsockfd, clientfd[MAX_CLIENTS], i;
    char buffer[1024], filename[256];
    pid_t pid;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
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
        newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting client");
            continue;
        }

        // Create a child process for each client
        pid = fork();
        if (pid < 0)
        {
            perror("Error creating child process");
            close(newsockfd);
            continue;
        }

        // Child process
        close(sockfd);
        memset(buffer, 0, 1024);

        // Receive file name from client
        recv(newsockfd, filename, 256, 0);

        // Open file and read data
        FILE *fp = fopen(filename, "r");
        if (fp == NULL)
        {
            perror("Error opening file");
            close(newsockfd);
            exit(1);
        }

        // Send file data to client
        while (fgets(buffer, 1024, fp) != NULL)
        {
            send(newsockfd, buffer, strlen(buffer), 0);
        }

        // Close file and connection
        fclose(fp);
        close(newsockfd);
        wait(NULL);
    }

    return 0;
}