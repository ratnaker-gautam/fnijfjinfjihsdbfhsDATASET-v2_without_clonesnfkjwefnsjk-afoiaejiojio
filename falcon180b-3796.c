//Falcon-180B DATASET v1.0 Category: Chat server ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/time.h>

#define TRUE 1
#define FALSE 0
#define PORT 8888
#define BACKLOG 10
#define BUF_SIZE 1024

int main(int argc, char *argv[])
{
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    int addrlen = sizeof(client_addr);

    if(argc!= 2)
    {
        printf("Usage:./server <IP Address>\n");
        exit(1);
    }

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if(listen_fd == -1)
    {
        perror("socket failed");
        exit(1);
    }

    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if(bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("bind failed");
        exit(1);
    }

    if(listen(listen_fd, BACKLOG) == -1)
    {
        perror("listen");
        exit(1);
    }

    while(TRUE)
    {
        printf("Waiting for connection...\n");
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addrlen);

        if(conn_fd == -1)
        {
            perror("accept");
            exit(1);
        }

        char buffer[BUF_SIZE];
        memset(buffer, 0, BUF_SIZE);

        send(conn_fd, "Welcome to the chat server\n", strlen("Welcome to the chat server\n"), 0);

        while(TRUE)
        {
            int bytes_received = recv(conn_fd, buffer, BUF_SIZE, 0);

            if(bytes_received <= 0)
            {
                perror("recv");
                exit(1);
            }

            printf("Received message: %s", buffer);

            send(conn_fd, buffer, bytes_received, 0);
        }

        close(conn_fd);
    }

    return 0;
}