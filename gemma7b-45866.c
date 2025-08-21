//Gemma-7B DATASET v1.0 Category: Socket programming ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

int main()
{
    int sockfd, newsockfd, clientlen, n, i, j, k, l, m, nread, data[1024], sock_reuseaddr, reuseaddr_len;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    sock_reuseaddr = 1;
    reuseaddr_len = sizeof(sock_reuseaddr);

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, (char *)&sock_reuseaddr, (int)reuseaddr_len);

    while (1)
    {
        newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        clientlen = recvfrom(newsockfd, data, 1024, 0, NULL, NULL);
        if (clientlen < 0)
        {
            perror("Error reading data");
            close(newsockfd);
            continue;
        }

        for (i = 0; i < clientlen; i++)
        {
            printf("%c", data[i]);
        }

        printf("\n");

        close(newsockfd);
    }

    return 0;
}