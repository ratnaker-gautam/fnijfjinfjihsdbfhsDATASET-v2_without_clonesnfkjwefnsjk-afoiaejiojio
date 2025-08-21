//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024

int main(int argc, char *argv[])
{
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    int addrlen = sizeof(client_addr);
    char buffer[BUF_SIZE];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1)
    {
        printf("Error creating socket\n");
        exit(1);
    }

    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1)
    {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(listen_fd, BACKLOG) == -1)
    {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (TRUE)
    {
        conn_fd = accept(listen_fd, (struct sockaddr*)&client_addr, &addrlen);
        if (conn_fd == -1)
        {
            printf("Error accepting connection\n");
            exit(1);
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (TRUE)
        {
            memset(buffer, 0, BUF_SIZE);
            if (recv(conn_fd, buffer, BUF_SIZE, 0) <= 0)
            {
                printf("Error receiving data\n");
                exit(1);
            }

            printf("Received message: %s", buffer);

            if (send(conn_fd, buffer, strlen(buffer), 0)!= strlen(buffer))
            {
                printf("Error sending data\n");
                exit(1);
            }
        }

        close(conn_fd);
    }

    close(listen_fd);
    return 0;
}