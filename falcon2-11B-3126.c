//Falcon2-11B DATASET v1.0 Category: Internet Speed Test Application ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 )
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8888);

    if ( bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0 )
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    if ( (portno = accept(sockfd, (struct sockaddr *) &serv_addr, (socklen_t*)&serv_addr)) < 0 )
    {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    if ( recv(portno, buffer, sizeof(buffer), 0) < 0 )
    {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    printf("Got the following message from client: %s\n", buffer);

    if ( send(portno, buffer, strlen(buffer), 0) < 0 )
    {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    close(portno);

    return 0;
}