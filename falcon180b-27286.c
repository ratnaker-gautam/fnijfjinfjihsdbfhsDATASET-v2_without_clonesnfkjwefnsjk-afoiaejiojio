//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER "speedtest.net"
#define PORT 80

int main(int argc, char *argv[])
{
    int sock, bytes_read, total_bytes_read = 0;
    char buffer[1024];
    char *ptr;
    struct sockaddr_in server;

    if(argc!= 2)
    {
        printf("Usage : %s <filename>\n", argv[0]);
        exit(0);
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if(sock == -1)
    {
        printf("Error creating socket\n");
        exit(0);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr(SERVER);

    if(connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1)
    {
        printf("Error connecting to server\n");
        exit(0);
    }

    FILE *fp;
    fp = fopen(argv[1], "rb");

    if(fp == NULL)
    {
        printf("Error opening file\n");
        exit(0);
    }

    while((bytes_read = fread(buffer, 1, sizeof(buffer), fp))!= 0)
    {
        total_bytes_read += bytes_read;
        send(sock, buffer, bytes_read, 0);
    }

    fclose(fp);

    close(sock);

    return 0;
}