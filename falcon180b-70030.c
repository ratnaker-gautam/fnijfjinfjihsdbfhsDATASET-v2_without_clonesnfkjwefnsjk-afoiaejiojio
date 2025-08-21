//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8888
#define BACKLOG 10

int main(int argc, char *argv[])
{
    int listen_fd, conn_fd, addrlen, new_socket, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if(listen_fd == -1)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    puts("socket created");

    memset(&serv_addr, '0', sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if(bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    puts("bind done");

    if(listen(listen_fd, BACKLOG) < 0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    puts("server is listening and waiting for a connection to accept");

    addrlen = sizeof(cli_addr);

    while(TRUE)
    {
        new_socket = accept(listen_fd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen);

        if(new_socket < 0)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        puts("new connection");

        if(fork() == 0)
        {
            close(listen_fd);

            while(TRUE)
            {
                valread = read(new_socket, buffer, 1024);

                if(valread <= 0)
                {
                    break;
                }

                write(STDOUT_FILENO, buffer, valread);
            }

            exit(EXIT_SUCCESS);
        }

        close(new_socket);
    }

    return 0;
}