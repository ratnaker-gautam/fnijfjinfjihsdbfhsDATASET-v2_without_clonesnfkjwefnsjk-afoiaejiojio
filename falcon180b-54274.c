//Falcon-180B DATASET v1.0 Category: Chat server ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define TRUE   1
#define FALSE  0
#define PORT 8888
#define BACKLOG 10

int main(int argc, char *argv[])
{
    int sd, addrlen, new_sd, valread, i, max_cli = 5;
    int cli_socket[max_cli];
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    for(i=0;i<max_cli;i++)
    {
        cli_socket[i] = 0;
    }

    sd = socket(AF_INET, SOCK_STREAM, 0);

    if(sd == 0)
    {
        perror("socket failed");
        exit(0);
    }

    bzero(&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if(bind(sd, (struct sockaddr*)&serv_addr, sizeof(serv_addr))<0)
    {
        perror("bind failed");
        exit(0);
    }

    if(listen(sd, BACKLOG)<0)
    {
        perror("listen");
        exit(0);
    }

    printf("\nChat Server is running on port %d\n", PORT);

    while(TRUE)
    {
        addrlen = sizeof(cli_addr);
        new_sd = accept(sd, (struct sockaddr*)&cli_addr, (socklen_t*)&addrlen);

        if((new_sd < 0) || (new_sd >= max_cli))
        {
            printf("\nConnection failed");
            close(new_sd);
            continue;
        }

        for(i=0;i<max_cli;i++)
        {
            if(cli_socket[i] == 0)
            {
                cli_socket[i] = new_sd;
                break;
            }
        }

        if(i == max_cli)
        {
            printf("\nMaximum clients connected");
            close(new_sd);
            continue;
        }

        printf("\nNew client connected\n");

        send(cli_socket[i], "Welcome to chat server", strlen("Welcome to chat server"), 0);
    }

    for(i=0;i<max_cli;i++)
    {
        if(cli_socket[i]>0)
        {
            close(cli_socket[i]);
        }
    }

    close(sd);

    return 0;
}