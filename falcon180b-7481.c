//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024

int main(int argc, char *argv[])
{
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];
    int n;

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1)
    {
        printf("socket failed\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("bind failed\n");
        exit(1);
    }

    if (listen(listen_fd, BACKLOG) < 0)
    {
        printf("listen failed\n");
        exit(1);
    }

    while (TRUE)
    {
        conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));
        if (conn_fd < 0)
        {
            printf("accept failed\n");
            exit(1);
        }

        printf("connection established with ip: %s and port: %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (TRUE)
        {
            memset(buffer, 0, BUF_SIZE);
            n = recv(conn_fd, buffer, BUF_SIZE, 0);
            if (n <= 0)
            {
                printf("recv failed\n");
                break;
            }

            printf("received message: %s\n", buffer);

            send(conn_fd, buffer, n, 0);
        }

        close(conn_fd);
    }

    close(listen_fd);
    return 0;
}