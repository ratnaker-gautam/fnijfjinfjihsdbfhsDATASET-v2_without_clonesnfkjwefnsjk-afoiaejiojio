//Gemma-7B DATASET v1.0 Category: Networking ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

int main()
{
    int sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd == -1)
    {
        perror("Error creating socket");
        exit(1);
    }

    struct sockaddr_in servaddr;
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1)
    {
        perror("Error binding socket");
        exit(1);
    }

    char buffer[1024];
    int n;

    while (1)
    {
        n = recv(sockfd, buffer, 1024, 0);
        if (n > 0)
        {
            printf("Received: %s\n", buffer);
            send(sockfd, buffer, n, 0);
        }
        else if (n == 0)
        {
            printf("Client disconnected\n");
            break;
        }
        else
        {
            perror("Error receiving data");
            break;
        }
    }

    close(sockfd);
    return 0;
}