//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <string.h>
#include <unistd.h>

#define PORT 8080

void scan(int port)
{
    int sockfd, sin_port, i, n;
    struct sockaddr_in sock_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd == -1)
    {
        perror("Error creating socket");
        return;
    }

    sin_port = htons(port);
    sock_addr.sin_family = AF_INET;
    sock_addr.sin_port = sin_port;

    if (connect(sockfd, (struct sockaddr *)&sock_addr, sizeof(sock_addr)) == -1)
    {
        perror("Error connecting to socket");
        close(sockfd);
        return;
    }

    n = write(sockfd, "Hello, world!", 13);
    if (n == -1)
    {
        perror("Error writing to socket");
        close(sockfd);
        return;
    }

    close(sockfd);

    for (i = port; i <= PORT; i++)
    {
        scan(i);
    }
}

int main()
{
    scan(PORT);

    return 0;
}