//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: active
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>

#define MAX 10000
#define PORT_RANGE_START 1
#define PORT_RANGE_END 65535
#define TIME_OUT 1000

int main(int argc, char *argv[])
{
    int sock, target_sock, max_sd, addrlen, port, i, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1025];
    int max_fds, master, j;
    fd_set readfds;

    if(argc!= 3)
    {
        printf("Usage : %s <hostname/ip> <port_range>\n",argv[0]);
        exit(1);
    }

    if((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("socket failed");
        exit(1);
    }

    if(inet_pton(AF_INET, argv[1], &serv_addr.sin_addr) <= 0)
    {
        printf("Invalid address/hostname\n");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT_RANGE_START);

    if(connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("connect failed");
        exit(1);
    }

    printf("Connected to %s\n", inet_ntoa(serv_addr.sin_addr));

    for(port = PORT_RANGE_START;port <= PORT_RANGE_END;port++)
    {
        if(send(sock, "PORT ", 5, 0)!= 5)
        {
            perror("send");
            exit(1);
        }

        if(send(sock, &port, sizeof(port), 0)!= sizeof(port))
        {
            perror("send");
            exit(1);
        }

        if(recv(sock, buffer, 1024, 0) <= 0)
        {
            printf("Port %d : Closed\n", port);
            continue;
        }

        if(strcmp(buffer, "200") == 0)
        {
            printf("Port %d : Open\n", port);
        }
        else
        {
            printf("Port %d : Unknown\n", port);
        }
    }

    close(sock);
    return 0;
}