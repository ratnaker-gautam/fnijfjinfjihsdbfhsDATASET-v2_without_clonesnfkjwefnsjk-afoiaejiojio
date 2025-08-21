//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/time.h>

#define MAX_DATA_SIZE 1024
#define SERVER_PORT 8080
#define SERVER_IP "192.168.1.2"

int main(int argc, char *argv[])
{
    int sock = 0;
    struct sockaddr_in server_addr;
    char send_data[MAX_DATA_SIZE];
    char recv_data[MAX_DATA_SIZE];
    int data_size = 0;
    int total_data_size = 0;
    int signal_strength = 0;
    int i = 0;

    if (argc!= 2)
    {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1)
    {
        printf("Error: socket() failed\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        printf("Error: connect() failed\n");
        exit(1);
    }

    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL)
    {
        printf("Error: file not found\n");
        exit(1);
    }

    fseek(fp, 0, SEEK_END);
    int file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    while ((data_size = fread(send_data, 1, MAX_DATA_SIZE, fp)) > 0)
    {
        total_data_size += data_size;
        send(sock, send_data, data_size, 0);
    }

    fclose(fp);

    while (1)
    {
        data_size = recv(sock, recv_data, MAX_DATA_SIZE, 0);
        if (data_size <= 0)
        {
            break;
        }

        for (i = 0; i < data_size; i++)
        {
            if (recv_data[i] == 'S')
            {
                signal_strength++;
            }
        }
    }

    printf("Signal strength: %d\n", signal_strength);

    close(sock);

    return 0;
}