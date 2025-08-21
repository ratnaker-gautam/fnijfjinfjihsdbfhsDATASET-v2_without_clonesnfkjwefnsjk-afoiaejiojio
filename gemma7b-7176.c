//Gemma-7B DATASET v1.0 Category: Networking ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define PORT 666

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, client_addr;
    char buffer[1024];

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

    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    while (1)
    {
        int nread = read(newsockfd, buffer, 1024);
        if (nread < 0)
        {
            perror("Error reading from socket");
            exit(1);
        }

        printf("Client: %s\n", buffer);

        int nwrite = write(newsockfd, buffer, nread);
        if (nwrite < 0)
        {
            perror("Error writing to socket");
            exit(1);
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