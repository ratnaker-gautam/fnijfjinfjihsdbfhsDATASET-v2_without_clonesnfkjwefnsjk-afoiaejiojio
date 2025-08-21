//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAXLINE 4096
#define PORT 8080
#define LISTENQ 5
#define TRUE 1
#define FALSE 0

int main(int argc, char *argv[])
{
    int listenfd, connfd, portno ;
    struct sockaddr_in serv_addr, cli_addr ;
    socklen_t clilen ;
    char buffer[MAXLINE];
    int n ;
    pid_t childpid ;

    //Create socket
    if ((listenfd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("socket failed");
        exit(1);
    }

    //Initialize server address structure
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    //Bind
    if (bind(listenfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr))<0)
    {
        perror("bind failed");
        exit(1);
    }

    //Listen
    if (listen(listenfd, LISTENQ) < 0)
    {
        perror("listen");
        exit(1);
    }

    while(TRUE)
    {
        //Accept a connection
        clilen = sizeof(cli_addr);
        connfd = accept(listenfd, (struct sockaddr *)&cli_addr, &clilen);

        if (connfd < 0)
        {
            perror("accept");
            exit(1);
        }

        //Create child process to handle request
        if ((childpid = fork()) == -1)
        {
            perror("fork");
            exit(1);
        }
        else if (childpid == 0)
        {
            //Child process
            close(listenfd);

            while(TRUE)
            {
                //Receive request
                n = recv(connfd, buffer, MAXLINE, 0);

                if (n <= 0)
                {
                    break;
                }

                //Send request to server
                send(connfd, buffer, n, 0);
            }

            close(connfd);
            exit(0);
        }
        else
        {
            //Parent process
            close(connfd);
        }
    }

    return 0;
}