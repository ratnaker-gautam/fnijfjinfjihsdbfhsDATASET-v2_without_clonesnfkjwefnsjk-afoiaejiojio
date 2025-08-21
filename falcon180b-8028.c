//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define MAX_CLIENTS 10
#define MAX_REQUESTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[])
{
    int master_socket, client_socket[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    int opt = 1;
    int addrlen = sizeof(client_addr[0]);
    int max_sd = 0;
    int activity = 0;
    fd_set master_fds, read_fds;

    for(int i = 0; i < MAX_CLIENTS; i++)
    {
        client_socket[i] = 0;
    }

    if((master_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        printf("Error creating socket\n");
        return 1;
    }

    if(setsockopt(master_socket,SOL_SOCKET,SO_REUSEADDR,&opt,sizeof(opt)))
    {
        printf("Error setting socket option\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if(bind(master_socket,(struct sockaddr*)&server_addr,sizeof(server_addr))<0)
    {
        printf("Error binding socket\n");
        return 1;
    }

    if(listen(master_socket,3)<0)
    {
        printf("Error listening on socket\n");
        return 1;
    }

    FD_ZERO(&master_fds);
    FD_SET(master_socket,&master_fds);

    while(1)
    {
        read_fds = master_fds;

        if(select(max_sd + 1, &read_fds, NULL, NULL, NULL) < 0)
        {
            printf("Error with select function\n");
            return 1;
        }

        for(int i = 0; i <= max_sd; i++)
        {
            if(FD_ISSET(i,&read_fds))
            {
                if(i == master_socket)
                {
                    addrlen = sizeof(client_addr[0]);
                    if((client_socket[max_sd] = accept(master_socket,(struct sockaddr*)&client_addr[max_sd],&addrlen)) < 0)
                    {
                        printf("Error accepting connection\n");
                        return 1;
                    }
                    printf("New client connected\n");
                    FD_SET(client_socket[max_sd],&master_fds);
                    max_sd++;
                }
                else
                {
                    char buffer[BUFFER_SIZE];
                    memset(buffer,0,BUFFER_SIZE);
                    if(recv(client_socket[i],buffer,BUFFER_SIZE,0) <= 0)
                    {
                        printf("Client disconnected\n");
                        close(client_socket[i]);
                        FD_CLR(client_socket[i],&master_fds);
                        for(int j = i; j < max_sd - 1; j++)
                        {
                            client_socket[j] = client_socket[j + 1];
                            client_addr[j] = client_addr[j + 1];
                        }
                        max_sd--;
                        i--;
                    }
                    else
                    {
                        printf("Message received from client %d : %s\n",i,buffer);
                    }
                }
            }
        }
    }

    return 0;
}