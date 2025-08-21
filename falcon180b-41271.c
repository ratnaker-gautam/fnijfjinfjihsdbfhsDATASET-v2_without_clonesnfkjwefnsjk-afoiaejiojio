//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define MAX_DATA_SIZE 1024
#define SERVER_IP "speedtest.net"
#define SERVER_PORT 80
#define NUM_REQUESTS 10
#define TIME_OUT 5

int main(int argc, char *argv[])
{
    int sock = 0;
    struct sockaddr_in server_addr;
    char buffer[MAX_DATA_SIZE];
    int bytes_sent = 0;
    int bytes_recv = 0;
    double total_time = 0;
    double avg_speed = 0;
    int i = 0;
    int max_speed = 0;
    time_t start_time, end_time;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if(sock == -1)
    {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    server_addr.sin_port = htons(SERVER_PORT);

    if(connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    for(i = 0 ; i < NUM_REQUESTS ; i++)
    {
        start_time = time(NULL);
        send(sock, "GET / HTTP/1.1\r\nHost: speedtest.net\r\nConnection: close\r\n\r\n", strlen("GET / HTTP/1.1\r\nHost: speedtest.net\r\nConnection: close\r\n\r\n"), 0);
        while(1)
        {
            bytes_recv = recv(sock, buffer, MAX_DATA_SIZE, 0);
            if(bytes_recv <= 0)
            {
                break;
            }
            total_time += (double)bytes_recv;
            if(max_speed < total_time)
            {
                max_speed = total_time;
            }
        }
        end_time = time(NULL);
        avg_speed = (double)max_speed / TIME_OUT;
        printf("Request %d completed in %ld seconds with speed of %lf bytes/second\n", i+1, end_time - start_time, avg_speed);
        total_time = 0;
        max_speed = 0;
        usleep(100000);
    }

    close(sock);
    return 0;
}