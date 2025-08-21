//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX 1024

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        printf("Error in socket creation\n");
        exit(1);
    }

    // Initialize server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the server address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("Error in binding\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0)
    {
        printf("Error in listening\n");
        exit(1);
    }

    while (1)
    {
        // Accept incoming connection
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0)
        {
            printf("Error in accepting\n");
            exit(1);
        }

        // Receive data from client
        memset(buffer, 0, MAX);
        if (recv(newsockfd, buffer, MAX, 0) < 0)
        {
            printf("Error in receiving\n");
            exit(1);
        }

        // Send data to client
        if (send(newsockfd, buffer, strlen(buffer), 0) < 0)
        {
            printf("Error in sending\n");
            exit(1);
        }

        // Close the connection
        close(newsockfd);
    }

    return 0;
}