//Gemma-7B DATASET v1.0 Category: Socket programming ; Style: portable
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd, clientlen;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    listen(sockfd, 5);

    while (1)
    {
        clientlen = sizeof(clientlen);
        newsockfd = accept(sockfd, (struct sockaddr *)&clientlen, NULL);

        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        printf("Client connected: %s\n", inet_ntoa((struct sockaddr_in *)&clientlen));

        // Send a welcome message to the client
        write(newsockfd, "Welcome to the server!", 20);

        // Receive a message from the client
        read(newsockfd, buffer, 1024);

        // Print the message received from the client
        printf("Message from client: %s\n", buffer);

        // Send a message back to the client
        write(newsockfd, "Message received!", 20);

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}