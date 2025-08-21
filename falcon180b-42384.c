//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: modular
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<errno.h>
#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 10

int main(int argc, char *argv[])
{
    int master_socket, client_socket[MAX_CLIENTS], client_len, new_socket, max_clients=0, activity, i=0;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[1024];
    fd_set readfds;

    if( (master_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if( bind(master_socket, (struct sockaddr*)&server_addr, sizeof(server_addr))<0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if( listen(master_socket, BACKLOG)<0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    FD_ZERO(&readfds);
    FD_SET(master_socket, &readfds);
    max_clients = master_socket;

    while(TRUE)
    {
        activity = select(max_clients+1, &readfds, NULL, NULL, NULL);

        if((activity<0) && (errno!=EINTR))
        {
            perror("select");
            exit(EXIT_FAILURE);
        }

        for(i=0; i<=max_clients; i++)
        {
            if(FD_ISSET(i, &readfds))
            {
                if(i==master_socket)
                {
                    if((new_socket=accept(master_socket, (struct sockaddr*)&client_addr[max_clients], \
                                                   &client_len))<0)
                    {
                        perror("accept");
                        exit(EXIT_FAILURE);
                    }
                    printf("New connection from %s:%d\n", inet_ntoa(client_addr[max_clients].sin_addr), \
                            ntohs(client_addr[max_clients].sin_port));
                    FD_SET(new_socket, &readfds);
                    max_clients++;
                }
                else
                {
                    memset(buffer, 0, sizeof(buffer));
                    if((recv(i, buffer, sizeof(buffer), 0))<=0)
                    {
                        perror("recv");
                        close(i);
                        FD_CLR(i, &readfds);
                        max_clients--;
                    }
                    else
                    {
                        printf("Received message from %s:%d : %s", inet_ntoa(client_addr[i].sin_addr), \
                                ntohs(client_addr[i].sin_port), buffer);
                    }
                }
            }
        }
    }

    return 0;
}