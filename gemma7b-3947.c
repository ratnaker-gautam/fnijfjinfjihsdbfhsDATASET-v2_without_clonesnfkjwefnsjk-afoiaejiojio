//Gemma-7B DATASET v1.0 Category: Firewall ; Style: portable
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8888

int main()
{
    int sockfd, newsockfd, pid, yes, i, clientlen, bufsize = 1024, recvbuf[bufsize], sendbuf[bufsize];
    struct sockaddr_in servaddr, clientaddr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        return 1;
    }

    while (yes = 1)
    {
        clientlen = sizeof(clientaddr);
        newsockfd = accept(sockfd, (struct sockaddr *)&clientaddr, &clientlen);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        pid = fork();
        if (pid < 0)
        {
            perror("Error forking");
            close(newsockfd);
            continue;
        }

        close(sockfd);
        sendbuf[0] = 'H';
        sendbuf[1] = 'E';
        sendbuf[2] = 'L';
        sendbuf[3] = 'O';
        sendbuf[4] = '\0';
        write(newsockfd, sendbuf, 5);

        wait(NULL);
        close(newsockfd);
    }

    return 0;
}