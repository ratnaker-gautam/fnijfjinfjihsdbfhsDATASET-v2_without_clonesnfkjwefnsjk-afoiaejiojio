//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: Donald Knuth
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buf[1024];

    portno = 8080;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5);
    cli_addr.sin_family = AF_INET;
    cli_addr.sin_port = htons(0);
    cli_addr.sin_addr.s_addr = INADDR_ANY;
    n = sizeof(serv_addr);
    sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &n);
    if (sockfd < 0)
    {
        perror("ERROR on accept");
        exit(1);
    }

    printf("Connection from %s:%d\n", inet_ntoa(serv_addr.sin_addr), ntohs(serv_addr.sin_port));

    while (1)
    {
        n = read(sockfd, buf, 1024);
        if (n < 0)
        {
            perror("ERROR reading from socket");
            exit(1);
        }
        if (n == 0)
            break;
        write(sockfd, buf, n);
    }

    close(sockfd);
    return 0;
}