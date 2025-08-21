//Falcon-180B DATASET v1.0 Category: Email Client ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFF_SIZE 1024
#define SERVER_PORT 8080

int main()
{
    int sock;
    struct sockaddr_in serv_addr;
    char send_buffer[BUFF_SIZE];
    char recv_buffer[BUFF_SIZE];

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(SERVER_PORT);

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        printf("Error opening socket\n");
        exit(1);
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1)
    {
        memset(send_buffer, 0, BUFF_SIZE);
        memset(recv_buffer, 0, BUFF_SIZE);

        printf("Enter command: ");
        fgets(send_buffer, BUFF_SIZE, stdin);

        send(sock, send_buffer, strlen(send_buffer), 0);
        recv(sock, recv_buffer, BUFF_SIZE, 0);

        printf("Server response: %s\n", recv_buffer);
    }

    close(sock);
    return 0;
}