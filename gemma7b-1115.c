//Gemma-7B DATASET v1.0 Category: Chat server ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd, port = PORT, bufsize = 1024, i, n;
    char buffer[bufsize];
    struct sockaddr_in server_addr, client_addr;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Binding to port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding to port");
        exit(1);
    }

    // Listening for clients
    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        // Sending welcome message
        snprintf(buffer, bufsize, "Welcome to the Cryptic C Chat Server, %s!", client_addr.sin_addr.s_addr);
        send(newsockfd, buffer, strlen(buffer), 0);

        // Chatting
        while (1)
        {
            // Receiving message
            n = recv(newsockfd, buffer, bufsize, 0);
            if (n < 0)
            {
                perror("Error receiving message");
                break;
            }

            // Sending message
            send(newsockfd, buffer, n, 0);

            // Checking for end-of-conversation
            if (strcmp(buffer, "END") == 0)
            {
                break;
            }
        }

        // Closing connection
        close(newsockfd);
    }

    return 0;
}