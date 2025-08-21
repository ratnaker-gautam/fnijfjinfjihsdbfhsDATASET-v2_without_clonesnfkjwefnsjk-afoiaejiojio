//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: puzzling
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<errno.h>
#include<arpa/inet.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<fcntl.h>

int main()
{
    int sd,s,new_sd,max_sd=0,i=0,n;
    int len;
    struct sockaddr_in serv_addr,cli_addr;
    char buffer[1024];
    fd_set readfds;

    FD_ZERO(&readfds);

    sd=socket(AF_INET,SOCK_STREAM,0);

    if(sd<0)
    {
        printf("socket creation failed");
        exit(0);
    }

    serv_addr.sin_family=AF_INET;
    serv_addr.sin_addr.s_addr=INADDR_ANY;
    serv_addr.sin_port=htons(9000);

    if(bind(sd,(struct sockaddr*)&serv_addr,sizeof(serv_addr))<0)
    {
        printf("bind failed");
        exit(0);
    }

    listen(sd,5);

    FD_SET(sd,&readfds);
    max_sd=sd;

    while(1)
    {
        readfds=readfds;

        if(select(max_sd+1,&readfds,NULL,NULL,NULL)<0)
        {
            printf("select error");
            exit(0);
        }

        for(i=0;i<=max_sd;i++)
        {
            if(FD_ISSET(i,&readfds))
            {
                if(i==sd)
                {
                    len=sizeof(cli_addr);
                    new_sd=accept(sd,(struct sockaddr*)&cli_addr,&len);

                    if(new_sd<0)
                    {
                        printf("accept error");
                        exit(0);
                    }

                    FD_SET(new_sd,&readfds);
                    max_sd=max_sd>new_sd?max_sd:new_sd;

                    printf("Connection with %s established\n",inet_ntoa(cli_addr.sin_addr));
                }
                else
                {
                    n=recv(i,buffer,1024,0);

                    if(n<0)
                    {
                        printf("recv error");
                        exit(0);
                    }

                    buffer[n]='\0';
                    printf("Received string is %s\n",buffer);
                }
            }
        }
    }

    return 0;
}