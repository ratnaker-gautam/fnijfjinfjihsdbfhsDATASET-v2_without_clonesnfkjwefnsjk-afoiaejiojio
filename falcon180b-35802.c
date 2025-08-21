//Falcon-180B DATASET v1.0 Category: Chat server ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <fcntl.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 5
#define BUF_SIZE 1024

int main(int argc, char* argv[])
{
    int listen_fd, conn_fd;
    int opt = TRUE;
    struct sockaddr_in serv_addr, cli_addr;
    char send_buf[BUF_SIZE], recv_buf[BUF_SIZE];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(listen_fd == -1)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if(bind(listen_fd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if(listen(listen_fd, BACKLOG) < 0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port %d\n", PORT);

    while(TRUE)
    {
        conn_fd = accept(listen_fd, (struct sockaddr*)&cli_addr, sizeof(cli_addr));
        if(conn_fd == -1)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Client connected with IP %s and port %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while(TRUE)
        {
            memset(recv_buf, 0, BUF_SIZE);
            int recv_len = recv(conn_fd, recv_buf, BUF_SIZE, 0);

            if(recv_len <= 0)
            {
                printf("Client disconnected\n");
                break;
            }

            send_buf[0] = '\0';
            strcat(send_buf, recv_buf);

            int send_len = send(conn_fd, send_buf, strlen(send_buf), 0);

            if(send_len <= 0)
            {
                printf("Client disconnected\n");
                break;
            }
        }

        close(conn_fd);
    }

    close(listen_fd);

    return 0;
}