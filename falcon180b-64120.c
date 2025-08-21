//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_DATA_SIZE 1024
#define SERVER_PORT "8080"
#define SERVER_ADDRESS "192.168.1.100"

int main()
{
    int sock = 0;
    struct sockaddr_in server_addr;
    char data[MAX_DATA_SIZE];
    int bytes_read = 0;
    int addr_len = sizeof(server_addr);

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1)
    {
        printf("Error creating socket\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(SERVER_PORT));
    server_addr.sin_addr.s_addr = inet_addr(SERVER_ADDRESS);

    if (connect(sock, (struct sockaddr *)&server_addr, addr_len) == -1)
    {
        printf("Error connecting to server\n");
        close(sock);
        return 1;
    }

    while (1)
    {
        bytes_read = read(sock, data, MAX_DATA_SIZE);

        if (bytes_read <= 0)
        {
            printf("Error reading data\n");
            close(sock);
            return 1;
        }

        data[bytes_read] = '\0';

        printf("Received data: %s\n", data);
    }

    close(sock);
    return 0;
}