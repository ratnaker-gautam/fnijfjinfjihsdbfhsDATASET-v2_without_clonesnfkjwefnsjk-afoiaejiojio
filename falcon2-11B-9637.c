//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

int main()
{
    int sockfd, n, portno, newsockfd, addrlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    char *request = "GET / HTTP/1.1\r\nHost: www.example.com\r\n\r\n";

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = 80;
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
        addrlen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &addrlen);
        if (newsockfd < 0)
        {
            perror("ERROR on accept");
            exit(1);
        }

        printf("Accepted connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while ((n = recv(newsockfd, buffer, 1024, 0)) > 0)
        {
            printf("Received %d bytes: %s\n", n, buffer);
            strcpy(buffer, request);
            if ((send(newsockfd, buffer, strlen(buffer), 0)) < 0)
            {
                perror("ERROR on sending");
                exit(1);
            }
            memset(buffer, 0, 1024);
            strcpy(buffer, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n");
            if ((send(newsockfd, buffer, strlen(buffer), 0)) < 0)
            {
                perror("ERROR on sending");
                exit(1);
            }
            memset(buffer, 0, 1024);
            strcpy(buffer, "<html><body>This is a proxy server.</body></html>");
            if ((send(newsockfd, buffer, strlen(buffer), 0)) < 0)
            {
                perror("ERROR on sending");
                exit(1);
            }
            close(newsockfd);
        }
        close(newsockfd);
    }

    close(sockfd);
    return 0;
}