//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in serv_addr, client_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    clientlen = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);

    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    char message[256];
    recv(newsockfd, message, 256, 0);

    if (strcmp(message, "UP") == 0)
    {
        printf("Website is UP!\n");
    }
    else
    {
        printf("Website is DOWN!\n");
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}