//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define LISTEN_PORT 8080

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, client_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(LISTEN_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(LISTEN_PORT);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    printf("Listening on port %d...\n", LISTEN_PORT);

    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    printf("Client connected: %s:%d\n", inet_ntop(&client_addr.sin_addr), ntohs(client_addr.sin_port));

    while (1)
    {
        memset(buffer, 0, 1024);
        int bytes_read = read(newsockfd, buffer, 1024);
        if (bytes_read > 0)
        {
            printf("Received: %s\n", buffer);
            write(newsockfd, buffer, bytes_read);
        }
        else if (bytes_read == 0)
        {
            printf("Client disconnected.\n");
            break;
        }
        else
        {
            perror("Error reading or writing");
            break;
        }
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}