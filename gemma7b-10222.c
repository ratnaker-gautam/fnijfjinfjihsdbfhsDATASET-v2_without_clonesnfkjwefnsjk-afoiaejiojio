//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd, clilen;
    struct sockaddr_in serv_addr, client_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clilen);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        char message[1024];
        recv(newsockfd, message, 1024, 0);
        printf("Received: %s\n", message);

        sprintf(message, "Hello, %s!", client_addr.sin_addr.s_addr);
        send(newsockfd, message, strlen(message), 0);

        close(newsockfd);
    }

    return 0;
}