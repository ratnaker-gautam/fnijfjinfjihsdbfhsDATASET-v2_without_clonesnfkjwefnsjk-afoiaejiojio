//Gemma-7B DATASET v1.0 Category: TCP/IP Programming ; Style: puzzling
#include <stdio.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <string.h>
#include <netdb.h>

#define PORT 8888
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, clilen;
    struct sockaddr_in servaddr, cliaddr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return -1;
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        return -1;
    }

    clilen = sizeof(cliaddr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        return -1;
    }

    char buffer[BUFFER_SIZE];
    int num_bytes;

    // Read data from the client
    num_bytes = read(newsockfd, buffer, BUFFER_SIZE);
    if (num_bytes < 0)
    {
        perror("Error reading data");
        return -1;
    }

    // Write data to the client
    num_bytes = write(newsockfd, buffer, num_bytes);
    if (num_bytes < 0)
    {
        perror("Error writing data");
        return -1;
    }

    // Close the connection
    close(newsockfd);

    return 0;
}