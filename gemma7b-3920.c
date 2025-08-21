//Gemma-7B DATASET v1.0 Category: Networking ; Style: surrealist
#include <stdio.h>
#include <netdb.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in sock_in, client_sock;
    char buffer[1024];
    int n, i;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    sock_in.sin_family = AF_INET;
    sock_in.sin_port = htons(PORT);
    sock_in.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr *)&sock_in, sizeof(sock_in));

    newsockfd = accept(sockfd, (struct sockaddr *)&client_sock, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    n = read(newsockfd, buffer, 1024);
    if (n < 0)
    {
        perror("Error reading from socket");
        exit(1);
    }

    for (i = 0; i < n; i++)
    {
        printf("%c", buffer[i]);
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}