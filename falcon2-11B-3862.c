//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    int sockfd, portno, n;
    struct sockaddr_in servaddr;
    char sendbuf[1024];
    char recvbuf[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("ERROR opening socket");
        exit(1);
    }

    memset((char *) &servaddr, '0', sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    portno = htons(80);
    servaddr.sin_port = portno;
    inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr);

    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0)
    {
        perror("ERROR connecting");
        exit(1);
    }

    while (1)
    {
        sprintf(sendbuf, "GET / HTTP/1.1\r\nHost: www.google.com\r\n\r\n");
        write(sockfd, sendbuf, strlen(sendbuf));
        n = read(sockfd, recvbuf, sizeof(recvbuf));
        if (n <= 0)
        {
            perror("ERROR reading from socket");
            exit(1);
        }
        else
        {
            printf("Response: %s\n", recvbuf);
        }
    }

    return 0;
}