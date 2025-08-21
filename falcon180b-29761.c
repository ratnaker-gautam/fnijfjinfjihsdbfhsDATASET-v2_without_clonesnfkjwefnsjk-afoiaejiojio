//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define MAX 100
#define PORT 8080
#define SA struct sockaddr
#define INVALID_SOCKET -1
#define SOCKET_ERROR -1

int main(int argc, char *argv[])
{
    int sock = INVALID_SOCKET;
    struct sockaddr_in serv_addr;
    char send_data[MAX];
    char recv_data[MAX];
    int len = 0;
    int recv_len = 0;

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET)
    {
        printf("socket failed with error %d\n", SOCKET_ERROR);
        return 1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    if (connect(sock, (SA *)&serv_addr, sizeof(serv_addr)) == SOCKET_ERROR)
    {
        printf("connect failed with error %d\n", SOCKET_ERROR);
        return 2;
    }

    printf("connected successfully\n");

    while (1)
    {
        printf("enter message to send: ");
        fgets(send_data, MAX, stdin);
        send_data[strcspn(send_data, "\r\n")] = '\0';
        len = strlen(send_data);

        if (send(sock, send_data, len, 0) == SOCKET_ERROR)
        {
            printf("send failed with error %d\n", SOCKET_ERROR);
            return 3;
        }

        memset(recv_data, 0, MAX);
        recv_len = recv(sock, recv_data, MAX, 0);

        if (recv_len <= 0)
        {
            printf("recv failed with error %d\n", SOCKET_ERROR);
            return 4;
        }

        printf("received message: %s\n", recv_data);
    }

    close(sock);
    return 0;
}