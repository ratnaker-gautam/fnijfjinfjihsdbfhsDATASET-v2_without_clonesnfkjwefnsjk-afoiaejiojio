//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <fcntl.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024

int main(int argc, char *argv[])
{
    int listen_fd, conn_fd, new_socket, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if(listen_fd == -1)
    {
        printf("\n Socket creation failed ");
        exit(0);
    }

    puts("Socket created");

    memset(&serv_addr, '0', sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if(bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr))<0)
    {
        printf("\n Bind failed ");
        exit(0);
    }

    puts("Bind done");

    if(listen(listen_fd, BACKLOG) < 0)
    {
        printf("\n Listen failed ");
        exit(0);
    }

    puts("Server is listening...");

    while(TRUE)
    {
        conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, \
                         sizeof(cli_addr));

        if(conn_fd < 0)
        {
            printf("\n Connection failed ");
            exit(0);
        }

        printf("\n Connection with %s established ", inet_ntoa(cli_addr.sin_addr));

        while(TRUE)
        {
            bzero(buffer, BUF_SIZE);

            valread = read(conn_fd, buffer, BUF_SIZE);

            if(valread <= 0)
            {
                printf("\n No data received ");
                break;
            }

            buffer[valread] = '\0';

            printf("\n Data received : %s", buffer);

            if(send(conn_fd, buffer, strlen(buffer), 0)!= strlen(buffer))
            {
                printf("\n Data send failed ");
                break;
            }
        }

        close(conn_fd);
    }

    close(listen_fd);
    return 0;
}