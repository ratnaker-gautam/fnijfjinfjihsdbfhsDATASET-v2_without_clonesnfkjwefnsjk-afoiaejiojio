//Falcon-180B DATASET v1.0 Category: Firewall ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define IP_MAX_LENGTH 16
#define PORT_MAX_LENGTH 6

int main()
{
    int sockfd, newsockfd, portno, opt = 1, addrlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    char ip_address[IP_MAX_LENGTH];
    char port[PORT_MAX_LENGTH];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == 0)
    {
        perror("socket failed");
        exit(1);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    portno = atoi("8080");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(1);
    }

    listen(sockfd, 5);

    addrlen = sizeof(cli_addr);
    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);
        if (newsockfd < 0)
        {
            perror("accept failed");
            exit(1);
        }

        inet_ntop(AF_INET, &cli_addr.sin_addr, ip_address, IP_MAX_LENGTH);
        sprintf(port, "%d", ntohs(cli_addr.sin_port));

        printf("Connection from %s:%s\n", ip_address, port);

        send(newsockfd, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n", strlen("HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n"), 0);
        close(newsockfd);
    }

    return 0;
}