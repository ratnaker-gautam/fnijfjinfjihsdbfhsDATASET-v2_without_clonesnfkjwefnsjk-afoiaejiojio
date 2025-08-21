//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_LINE 1024
#define PORT "80"

int main()
{
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char send_line[MAX_LINE], recv_line[MAX_LINE];
    int maxd = 0, n = 0;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    portno = atoi(PORT);

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &maxd);
        if (newsockfd < 0)
        {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        n = read(newsockfd, recv_line, MAX_LINE);
        if (n < 0)
        {
            perror("read failed");
            exit(EXIT_FAILURE);
        }

        recv_line[n] = '\0';

        printf("Received string: %s\n", recv_line);

        send(newsockfd, send_line, strlen(send_line), 0);

        close(newsockfd);
    }

    return 0;
}