//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/time.h>
#include <sys/resource.h>

#define TRUE  1
#define FALSE 0
#define MAX 100
#define MIN_THRESHOLD 10
#define MAX_THRESHOLD 80
#define STEP_SIZE 5

int main(int argc, char *argv[])
{
    int sock = -1, new_socket = -1, val = 1, client_len, ret, i;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];
    fd_set master_fds, read_fds;
    struct timeval tv;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, (char *)&val, sizeof(val)))
    {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 5) < 0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    FD_ZERO(&master_fds);
    FD_SET(sock, &master_fds);
    tv.tv_sec = 0;
    tv.tv_usec = 0;

    while (TRUE)
    {
        read_fds = master_fds;
        ret = select(FD_SETSIZE, &read_fds, NULL, NULL, &tv);

        if (ret < 0)
        {
            perror("select");
            exit(EXIT_FAILURE);
        }

        if (FD_ISSET(sock, &read_fds))
        {
            client_len = sizeof(client_addr);
            new_socket = accept(sock, (struct sockaddr *)&client_addr, &client_len);

            if (new_socket < 0)
            {
                perror("accept");
                exit(EXIT_FAILURE);
            }

            FD_SET(new_socket, &master_fds);
        }

        for (i = 0; i <= sock; i++)
        {
            if (FD_ISSET(i, &read_fds))
            {
                if (i == sock)
                {
                    if ((ret = recv(i, buffer, sizeof(buffer), 0)) <= 0)
                    {
                        close(i);
                        FD_CLR(i, &master_fds);
                        continue;
                    }

                    send(new_socket, buffer, strlen(buffer), 0);
                }
                else
                {
                    if ((ret = recv(i, buffer, sizeof(buffer), 0)) <= 0)
                    {
                        close(i);
                        FD_CLR(i, &master_fds);
                        continue;
                    }

                    if (send(sock, buffer, strlen(buffer), 0)!= strlen(buffer))
                    {
                        perror("send");
                    }
                }
            }
        }
    }

    return 0;
}