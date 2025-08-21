//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/wait.h>

#define PORT 8080
#define BACKLOG 10
#define TRUE 1
#define FALSE 0
#define BUF_SIZE 1024

int main(int argc, char *argv[])
{
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    int opt = TRUE;
    char buffer[BUF_SIZE];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1)
    {
        printf("socket failed\n");
        exit(1);
    }

    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        printf("bind failed\n");
        exit(1);
    }

    if (listen(listen_fd, BACKLOG) == -1)
    {
        printf("listen failed\n");
        exit(1);
    }

    while (TRUE)
    {
        addr_size = sizeof(client_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addr_size);
        if (conn_fd == -1)
        {
            printf("accept failed\n");
            exit(1);
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        if (fork() == 0)
        {
            close(listen_fd);

            while (TRUE)
            {
                memset(buffer, 0, BUF_SIZE);
                if (recv(conn_fd, buffer, BUF_SIZE, 0) <= 0)
                {
                    printf("recv failed\n");
                    exit(1);
                }

                printf("Received message: %s\n", buffer);

                if (send(conn_fd, buffer, strlen(buffer), 0) <= 0)
                {
                    printf("send failed\n");
                    exit(1);
                }
            }
        }
        else
        {
            close(conn_fd);
        }
    }

    return 0;
}