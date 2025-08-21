//Falcon-180B DATASET v1.0 Category: Email Client ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define MAX 1000
#define PORT 8888

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, clilen, i;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        printf("Error : Unable to create socket\n");

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        printf("Error : Unable to bind\n");

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);
    puts("Waiting for connections...");

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, \
                                (socklen_t*)&clilen);
        if (newsockfd < 0)
            printf("Error : Unable to accept\n");
        else
        {
            printf("Connection accepted\n");
            fcntl(newsockfd, F_SETFL, O_NONBLOCK);
            for (i = 0; i < 10; i++)
            {
                if (send(newsockfd, "Welcome to the server\n", 25, 0)!= 25)
                    printf("Error : Unable to send\n");
                else
                    printf("Message sent\n");
            }
            close(newsockfd);
        }
    }

    return 0;
}