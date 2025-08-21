//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: inquisitive
#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));

    portno = 8080; // Server port
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5);

    while (1)
    {
        sockfd = accept(sockfd, NULL, NULL);
        if (sockfd < 0)
        {
            perror("ERROR on accept");
            exit(1);
        }

        char buffer[1024];
        n = read(sockfd, buffer, 1024);
        if (n < 0)
        {
            perror("ERROR reading from socket");
            exit(1);
        }

        printf("Received: %s\n", buffer);

        send(sockfd, buffer, n, 0);
        close(sockfd);
    }

    return 0;
}