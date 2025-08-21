//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: scalable
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PORTS 65535

void scan(int port)
{
    int sockfd, connfd;
    struct sockaddr_in servaddr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return;
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);
    servaddr.sin_addr.s_addr = inet_addr("192.168.1.1");

    connfd = connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
    if (connfd < 0)
    {
        perror("Error connecting to socket");
        return;
    }

    write(connfd, "Hello, world!", 13);
    read(connfd, buffer, 1024);
    printf("Received: %s\n", buffer);

    close(connfd);
    close(sockfd);
}

int main()
{
    int i;

    for (i = 0; i < MAX_PORTS; i++)
    {
        scan(i);
    }

    return 0;
}