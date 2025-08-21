//Gemma-7B DATASET v1.0 Category: Networking ; Style: light-weight
#include <stdio.h>
#include <netdb.h>
#include <unistd.h>

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, client_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        return 1;
    }

    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        return 1;
    }

    printf("Client connected: %s:%d\n", inet_ntop(AF_INET, &client_addr.sin_addr, buffer, sizeof(buffer)), ntohs(client_addr.sin_port));

    while (1)
    {
        int nread = read(newsockfd, buffer, 1024);
        if (nread < 0)
        {
            perror("Error reading from socket");
            break;
        }

        printf("Client: %s\n", buffer);

        int nwrite = write(newsockfd, buffer, nread);
        if (nwrite < 0)
        {
            perror("Error writing to socket");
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