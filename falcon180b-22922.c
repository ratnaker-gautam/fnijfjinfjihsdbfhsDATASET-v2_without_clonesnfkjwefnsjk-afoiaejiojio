//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFFERSIZE 1024

void error(char *msg)
{
    perror(msg);
    exit(1);
}

int main()
{
    int sockfd, newsockfd, len;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFERSIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("socket failed");

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error("bind failed");

    listen(sockfd, 5);

    while (1)
    {
        len = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &len);
        if (newsockfd < 0)
            error("accept failed");

        printf("Connected with %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1)
        {
            bzero(buffer, BUFFERSIZE);
            read(newsockfd, buffer, BUFFERSIZE);

            printf("Received message: %s\n", buffer);

            if (strcmp(buffer, "QUIT") == 0)
            {
                printf("Client disconnected\n");
                close(newsockfd);
                break;
            }

            send(newsockfd, buffer, strlen(buffer), 0);
        }
    }

    close(sockfd);

    return 0;
}