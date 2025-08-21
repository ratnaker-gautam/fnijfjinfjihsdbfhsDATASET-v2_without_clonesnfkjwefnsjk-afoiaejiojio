//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: romantic
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<errno.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>

#define PORT 8080
#define MAX 100

int main()
{
    int sd,new_sd;
    struct sockaddr_in serv_addr,cli_addr;
    char buffer[MAX];
    int len;
    char *message = "HELLO, I LOVE YOU!";

    sd = socket(AF_INET,SOCK_STREAM,0);

    if(sd == 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    printf("SOCKET CREATED\n");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if(bind(sd,(struct sockaddr *)&serv_addr,sizeof(serv_addr))<0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    printf("BINDING DONE\n");

    if(listen(sd,5) < 0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("LISTENING...\n");

    len = sizeof(cli_addr);

    while(1)
    {
        new_sd = accept(sd, (struct sockaddr*)&cli_addr, (socklen_t*)&len);

        if(new_sd < 0)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("CONNECTION ESTABLISHED\n");

        send(new_sd,message,strlen(message),0);

        close(new_sd);
    }

    return 0;
}