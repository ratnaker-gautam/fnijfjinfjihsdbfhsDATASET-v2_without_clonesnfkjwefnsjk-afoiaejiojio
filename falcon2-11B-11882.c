//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];
    struct hostent *server;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        perror("ERROR opening socket");
        exit(1);
    }

    portno = htons(10000);

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = portno;

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("ERROR on binding");
        exit(1);
    }

    if (listen(sockfd, 3) < 0)
    {
        perror("ERROR on listening");
        exit(1);
    }

    printf("Waiting for a connection...\n");
    if ((n = accept(sockfd, (struct sockaddr *) &serv_addr, (socklen_t *) &serv_addr)) < 0)
    {
        perror("ERROR on accept");
        exit(1);
    }

    printf("Connection from %s:%d\n", inet_ntoa(serv_addr.sin_addr), ntohs(serv_addr.sin_port));
    for (;;)
    {
        bzero(buffer, 1024);
        n = read(sockfd, buffer, 1024);
        if (n < 0)
        {
            perror("ERROR reading from socket");
            exit(1);
        }
        printf("%s", buffer);
    }

    return 0;
}