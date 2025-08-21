//Gemma-7B DATASET v1.0 Category: Firewall ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

int main()
{
    int sockfd, newsockfd, clilen, n, flag = 0;
    char buffer[1024], msg[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));

    // Listen for connections
    listen(sockfd, &clilen);

    // Accept a connection
    newsockfd = accept(sockfd, (struct sockaddr *)NULL, NULL);

    // Read data from the client
    n = read(newsockfd, buffer, 1024);

    // Check if the data is a command
    if (strcmp(buffer, "command") == 0)
    {
        flag = 1;
    }

    // If the data is a command, execute it
    if (flag)
    {
        // Get the command from the client
        char command[1024];
        strcpy(command, buffer + 8);

        // Execute the command
        system(command);

        // Send a response to the client
        strcpy(msg, "Command executed");
        write(newsockfd, msg, strlen(msg));
    }

    // Close the connection
    close(newsockfd);

    return 0;
}