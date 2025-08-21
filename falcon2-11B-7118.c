//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: Romeo and Juliet
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define PORT 8080

int main(void)
{
    int sockfd, newsockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buf[256];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("ERROR opening socket");
        return 1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("ERROR on binding");
        return 1;
    }

    listen(sockfd, 3);

    while (1)
    {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0)
        {
            perror("ERROR on accept");
            continue;
        }

        printf("New connection\n");

        while (1)
        {
            clilen = sizeof(buf);
            recv(newsockfd, buf, sizeof(buf), 0);
            if (strcmp(buf, "quit") == 0)
                break;
            send(newsockfd, "ACK", 3, 0);
        }

        printf("Closing connection\n");
        close(newsockfd);
    }

    close(sockfd);
    return 0;
}