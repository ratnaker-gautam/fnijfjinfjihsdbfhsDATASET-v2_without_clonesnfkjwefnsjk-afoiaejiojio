//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>
#include <sys/time.h>

#define PORT 8080
#define BACKLOG 10

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, clilen, client_socket;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    int n;
    time_t ticks;
    struct tm *tm_struct;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("socket failed");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(1);
    }

    listen(sockfd, BACKLOG);
    printf("Server is listening on port %d\n", PORT);

    while (1)
    {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);

        if (newsockfd < 0)
        {
            perror("accept failed");
            exit(1);
        }

        printf("Connection established with client at IP address %s and port %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1)
        {
            bzero(buffer, sizeof(buffer));
            n = read(newsockfd, buffer, sizeof(buffer));

            if (n < 0)
            {
                perror("read failed");
                exit(1);
            }

            if (n == 0)
            {
                printf("Client has disconnected\n");
                close(newsockfd);
                break;
            }

            buffer[n] = '\0';
            printf("Received message from client: %s\n", buffer);

            ticks = time(NULL);
            tm_struct = localtime(&ticks);

            sprintf(buffer, "Current date and time: %s", asctime(tm_struct));
            send(newsockfd, buffer, strlen(buffer), 0);
        }
    }

    return 0;
}