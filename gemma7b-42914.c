//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: enthusiastic
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define HOST "192.168.1.1"
#define PORT 8080

int main()
{
    int sockfd, newsockfd, port;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[1024];

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8));
    if (sockfd < 0)
    {
        perror("Socket error");
        return 1;
    }

    // Bind socket to port
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Bind error");
        return 1;
    }

    // Listen for connections
    listen(sockfd, 5);

    // Accept connection
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, NULL);
    if (newsockfd < 0)
    {
        perror("Accept error");
        return 1;
    }

    // Receive data
    recv(newsockfd, buffer, 1024, 0);

    // Print data
    printf("Received data: %s", buffer);

    // Send data
    send(newsockfd, buffer, 1024, 0);

    // Close connection
    close(newsockfd);

    return 0;
}