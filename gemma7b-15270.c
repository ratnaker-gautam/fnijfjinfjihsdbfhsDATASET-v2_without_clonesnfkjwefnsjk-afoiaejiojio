//Gemma-7B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>

#define PORT 8888
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in server_addr, client_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    listen(sockfd, &clientlen);

    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, (int *)&clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    char buffer[BUFFER_SIZE];

    while (1)
    {
        memset(buffer, 0, BUFFER_SIZE);

        int bytesRead = read(newsockfd, buffer, BUFFER_SIZE);

        if (bytesRead > 0)
        {
            printf("Received: %s\n", buffer);
        }
        else if (bytesRead == 0)
        {
            printf("Client disconnected.\n");
            break;
        }
        else
        {
            perror("Error reading from socket");
            break;
        }

        memset(buffer, 0, BUFFER_SIZE);

        printf("Enter message: ");
        scanf("%s", buffer);

        int bytesSent = write(newsockfd, buffer, BUFFER_SIZE);

        if (bytesSent < 0)
        {
            perror("Error writing to socket");
            break;
        }
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}