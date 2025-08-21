//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    char *ip = "192.168.1.1";
    int port = 8080;
    int sockfd, newsockfd, n, m;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[256];
    char on[] = "ON";
    char off[] = "OFF";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("Socket creation failed");
        exit(1);
    }

    bzero((char *)&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(ip);
    serv_addr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Bind failed");
        exit(1);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0)
        {
            perror("Accept failed");
            continue;
        }

        bzero(buffer, 256);
        n = read(newsockfd, buffer, 255);
        if (n < 0)
        {
            perror("Read failed");
            close(newsockfd);
            continue;
        }

        if (strcmp(buffer, on) == 0)
        {
            printf("Light turned ON\n");
            m = write(newsockfd, on, strlen(on));
            if (m < 0)
            {
                perror("Write failed");
                close(newsockfd);
                continue;
            }
        }
        else if (strcmp(buffer, off) == 0)
        {
            printf("Light turned OFF\n");
            m = write(newsockfd, off, strlen(off));
            if (m < 0)
            {
                perror("Write failed");
                close(newsockfd);
                continue;
            }
        }
        else
        {
            printf("Invalid command\n");
            m = write(newsockfd, "Invalid command", strlen("Invalid command"));
            if (m < 0)
            {
                perror("Write failed");
                close(newsockfd);
                continue;
            }
        }

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}