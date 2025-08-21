//Gemma-7B DATASET v1.0 Category: Socket programming ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

int main()
{
    int sockfd, newsockfd, portno = 8080, clilen, flag = 1;
    char buf[1024], message[1024] = "YOU GOT GOT ME!";

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    if (bind(sockfd, NULL, 0) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, &clilen);

    // Accept a connection
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Send a message to the client
    send(newsockfd, message, strlen(message), 0);

    // Receive a message from the client
    recv(newsockfd, buf, 1024, 0);

    // Check if the client has sent a message
    if (strcmp(buf, "HELLO") == 0)
    {
        // Send a message back to the client
        send(newsockfd, "HELLO, WORLD!", strlen("HELLO, WORLD!"), 0);
    }

    // Close the connection
    close(newsockfd);

    // Close the socket
    close(sockfd);

    return 0;
}