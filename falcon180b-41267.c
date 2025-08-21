//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: shocked
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<errno.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<sys/wait.h>

#define MAX 100
#define PORT 8080
#define SA struct sockaddr

int main()
{
    int listen_sock, client_sock[10], max_clients = 0, sd;
    int opt = 1;
    struct sockaddr_in serv_addr, cli_addr[10];

    listen_sock = socket(AF_INET, SOCK_STREAM, 0);

    if(listen_sock == -1)
    {
        printf("\n Socket creation failed \n");
        exit(0);
    }

    setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if(bind(listen_sock, (SA*)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("\n Bind Failed \n");
        exit(0);
    }

    if(listen(listen_sock, 3) < 0)
    {
        printf("\n Listen Failed \n");
        exit(0);
    }

    printf("\n Server is listening on port %d \n", PORT);

    while(1)
    {
        printf("\n Waiting for connections...\n");
        socklen_t addr_size;
        for(int i=0; i<10; i++)
        {
            addr_size = sizeof(cli_addr[i]);
            if((sd = accept(listen_sock, (SA*)&cli_addr[i], &addr_size)) < 0)
            {
                printf("\n Accept Failed \n");
                exit(0);
            }
            printf("\n Connection accepted from %s:%d\n", inet_ntoa(cli_addr[i].sin_addr), ntohs(cli_addr[i].sin_port));
            if(fork() == 0)
            {
                close(listen_sock);
                char buffer[MAX];
                int n;
                while((n = read(sd, buffer, MAX)) > 0)
                {
                    write(STDOUT_FILENO, buffer, n);
                }
                close(sd);
                exit(0);
            }
            else
            {
                close(sd);
            }
        }
    }

    return 0;
}