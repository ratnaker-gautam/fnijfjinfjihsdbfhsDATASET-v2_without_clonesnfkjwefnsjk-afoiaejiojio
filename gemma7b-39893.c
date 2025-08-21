//Gemma-7B DATASET v1.0 Category: Networking ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8888);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    printf("Waiting for client...");

    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    while (1)
    {
        int nread = read(newsockfd, buffer, 1024);
        if (nread < 0)
        {
            perror("Error reading");
            break;
        }

        printf("Client: %s\n", buffer);

        int nwrite = write(newsockfd, buffer, nread);
        if (nwrite < 0)
        {
            perror("Error writing");
            break;
        }

        if (strcmp(buffer, "quit") == 0)
        {
            break;
        }
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}