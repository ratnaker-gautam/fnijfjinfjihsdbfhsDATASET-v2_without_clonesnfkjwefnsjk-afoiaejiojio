//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define TRUE 1
#define FALSE 0
#define PORT_NUMBER "80"
#define MAX 65535

int main(int argc, char *argv[])
{
    int sock, valread, sd;
    struct sockaddr_in serv_addr;
    char send_data[1024];
    char recv_data[1024];
    int port = 0;
    int opt = 1;
    char *ip = argv[1];

    if (argc!= 2)
    {
        printf("Usage: %s <IP Address>\n", argv[0]);
        exit(1);
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == 0)
    {
        printf("socket failed\n");
        exit(1);
    }

    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)))
    {
        printf("setsockopt");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(ip);
    serv_addr.sin_port = htons(atoi(PORT_NUMBER));

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("connect failed\n");
        exit(1);
    }

    while (port < MAX)
    {
        sprintf(send_data, "GET / HTTP/1.1\r\nHost: %s\r\n\r\n", ip);
        send(sock, send_data, strlen(send_data), 0);

        memset(recv_data, 0, sizeof(recv_data));
        valread = read(sock, recv_data, sizeof(recv_data));

        if (valread > 0)
        {
            if (strstr(recv_data, "200 OK")!= NULL)
            {
                printf("Port %d is open\n", port);
            }
        }

        close(sock);
        sock = socket(AF_INET, SOCK_STREAM, 0);

        if (sock == 0)
        {
            printf("socket failed\n");
            exit(1);
        }

        if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)))
        {
            printf("setsockopt");
            exit(1);
        }

        serv_addr.sin_family = AF_INET;
        serv_addr.sin_addr.s_addr = inet_addr(ip);
        serv_addr.sin_port = htons(port);

        if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        {
            printf("connect failed\n");
            exit(1);
        }

        port++;
    }

    close(sock);
    return 0;
}