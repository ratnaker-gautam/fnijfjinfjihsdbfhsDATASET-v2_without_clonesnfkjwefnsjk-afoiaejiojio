//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define SERVER "speedtest.net"
#define PORT 80
#define MAX_DATA_SIZE 1024
#define NUM_REQUESTS 10
#define TIME_OUT 2

void error_handling(char *message);

int main(void) {
    int sock;
    struct sockaddr_in server_addr;
    char send_data[MAX_DATA_SIZE];
    char recv_data[MAX_DATA_SIZE];
    int num_bytes;
    long int start_time, end_time;
    double total_time;
    int i;
    double avg_speed;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        error_handling("socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("connect failed");
    }

    for (i = 0; i < NUM_REQUESTS; i++) {
        sprintf(send_data, "GET / HTTP/1.0\r\nHost: %s\r\n\r\n", SERVER);
        send(sock, send_data, strlen(send_data), 0);

        memset(recv_data, 0, MAX_DATA_SIZE);
        num_bytes = recv(sock, recv_data, MAX_DATA_SIZE, 0);

        if (num_bytes <= 0) {
            error_handling("recv failed");
        }

        start_time = time(NULL);
        while (1) {
            usleep(100000);
            num_bytes = recv(sock, recv_data, MAX_DATA_SIZE, 0);

            if (num_bytes <= 0 || strstr(recv_data, "</html>")) {
                end_time = time(NULL);
                break;
            }
        }

        total_time = difftime(end_time, start_time);
    }

    avg_speed = (double)((double)NUM_REQUESTS * MAX_DATA_SIZE / (double)total_time) / 1024;

    printf(" medieval internet speed: %.2f kb/s\n", avg_speed);

    close(sock);
    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}