//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    struct hostent *server;
    char buffer[1024];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("ERROR opening socket");

    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = 8080;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
        error("ERROR on binding");

    listen(sockfd, 5);

    puts("Server is listening...");

    while (1)
    {
        if ((newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, sizeof(cli_addr))) < 0)
            error("ERROR on accept");

        printf("New connection from %s\n", inet_ntoa(cli_addr.sin_addr));

        while (1)
        {
            bzero(buffer, sizeof(buffer));
            n = read(newsockfd, buffer, sizeof(buffer));

            if (n < 0)
                error("ERROR reading from socket");

            if (n == 0)
                break;

            write(newsockfd, buffer, n);
        }

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}