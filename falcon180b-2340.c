//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BACKLOG 5

int main(int argc, char *argv[])
{
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[1024];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_fd == -1)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_fd, BACKLOG) < 0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1)
    {
        clilen = sizeof(cli_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, &clilen);

        if (conn_fd < 0)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        send(conn_fd, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        while (1)
        {
            memset(buffer, 0, sizeof(buffer));

            if (recv(conn_fd, buffer, sizeof(buffer), 0) <= 0)
            {
                close(conn_fd);
                break;
            }

            printf("Received message: %s\n", buffer);

            if (strcmp(buffer, "bye") == 0)
            {
                send(conn_fd, "Goodbye!\n", strlen("Goodbye!\n"), 0);
                break;
            }
        }
    }

    return 0;
}