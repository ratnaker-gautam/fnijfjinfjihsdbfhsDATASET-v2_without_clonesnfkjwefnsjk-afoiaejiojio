//Falcon-180B DATASET v1.0 Category: Networking ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define PORT 8080
#define BACKLOG 10

void error_handling(char *message);

int main(int argc, char *argv[])
{
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    int addrlen = sizeof(cli_addr);

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if(listen_fd == -1)
    {
        error_handling("socket failed");
        exit(1);
    }

    if(setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
    {
        error_handling("setsockopt");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if(bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)))
    {
        error_handling("bind failed");
        exit(1);
    }

    if(listen(listen_fd, BACKLOG))
    {
        error_handling("listen");
        exit(1);
    }

    printf("Server is listening on port %d\n", PORT);

    while(1)
    {
        conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, &addrlen);

        if(conn_fd == -1)
        {
            error_handling("accept");
            exit(1);
        }

        printf("Connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        close(conn_fd);
    }

    return 0;
}

void error_handling(char *message)
{
    perror(message);
    exit(1);
}