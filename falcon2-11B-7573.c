//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CONN 5
#define PORT 8080
#define BUFF_SIZE 4096

int main()
{
    int sockfd, clilen;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[BUFF_SIZE];

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        printf("Error: socket creation failed\n");
        return 1;
    }

    // Set up server address
    memset((char *)&servaddr, '\0', sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Bind the socket to a specific port
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        printf("Error: binding failed\n");
        return 1;
    }

    while (1)
    {
        // Accept a connection
        if ((clilen = sizeof(cliaddr)) < 0)
        {
            printf("Error: accept failed\n");
            return 1;
        }

        if ((clilen = connect(sockfd, (struct sockaddr *)&cliaddr, sizeof(cliaddr))) < 0)
        {
            printf("Error: connecting to client failed\n");
            return 1;
        }

        // Read data from client
        if (read(sockfd, buffer, BUFF_SIZE) < 0)
        {
            printf("Error: reading from client failed\n");
            return 1;
        }

        // Print received data
        printf("%s", buffer);

        // Write data to client
        if (write(sockfd, buffer, strlen(buffer)) < 0)
        {
            printf("Error: writing to client failed\n");
            return 1;
        }

        // Close the connection
        close(sockfd);
    }

    return 0;
}