//Gemma-7B DATASET v1.0 Category: Interprocess communication ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

int main()
{
    int sockfd, newsockfd, portnum = 5000, clientlen, recvlen;
    char msg[1000], username[20];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(portnum));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    listen(sockfd, 5);

    // Accept a connection
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Get the client's username
    recvlen = read(newsockfd, username, 20);
    if (recvlen < 0)
    {
        perror("Error reading username");
        exit(1);
    }

    // Send a welcome message
    sprintf(msg, "Welcome, %s!", username);
    send(newsockfd, msg, strlen(msg), 0);

    // Have a conversation
    while (1)
    {
        // Receive a message from the client
        recvlen = read(newsockfd, msg, 1000);
        if (recvlen < 0)
        {
            perror("Error reading message");
            exit(1);
        }

        // Print the message to the console
        printf("%s: %s\n", username, msg);

        // Send a message back to the client
        sprintf(msg, "Your message: %s", msg);
        send(newsockfd, msg, strlen(msg), 0);

        // Check if the client wants to quit
        if (strcmp(msg, "quit") == 0)
        {
            break;
        }
    }

    // Close the connection
    close(newsockfd);

    return 0;
}