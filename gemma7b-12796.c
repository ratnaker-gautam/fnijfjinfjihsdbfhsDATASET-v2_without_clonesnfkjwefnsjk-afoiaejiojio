//Gemma-7B DATASET v1.0 Category: Networking ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8888

int main()
{
    int sockfd;
    int newsockfd;
    struct sockaddr_in servaddr;
    struct sockaddr_in cliaddr;
    socklen_t clilen;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    clilen = sizeof(cliaddr);

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        printf("Client connected: %s:%d\n", inet_ntop(&cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        // Send a welcome message to the client
        write(newsockfd, "Welcome to the server!", 20);

        // Receive a message from the client
        read(newsockfd, buffer, 1024);

        // Print the client's message
        printf("Client message: %s\n", buffer);

        // Send a response to the client
        write(newsockfd, "Hello, client!", 16);

        // Close the connection
        close(newsockfd);
    }

    close(sockfd);

    return 0;
}