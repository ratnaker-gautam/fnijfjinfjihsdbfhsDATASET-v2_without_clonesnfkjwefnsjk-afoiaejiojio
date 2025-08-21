//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUF_SIZE 4096
#define SERVER_ADDR "speedtest.net"
#define SERVER_PORT 80
#define NUM_REQUESTS 10
#define TIMEOUT_MS 5000

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char send_buf[BUF_SIZE];
    char recv_buf[BUF_SIZE];
    int bytes_sent, bytes_recv;
    double total_time = 0.0;
    double avg_speed = 0.0;

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (inet_pton(AF_INET, SERVER_ADDR, &server_addr.sin_addr) <= 0) {
        printf("Error resolving server address\n");
        exit(1);
    }

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    for (int i = 0; i < NUM_REQUESTS; i++) {
        sprintf(send_buf, "GET / HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", SERVER_ADDR);
        bytes_sent = send(sock, send_buf, strlen(send_buf), 0);
        if (bytes_sent <= 0) {
            printf("Error sending request\n");
            exit(1);
        }

        memset(recv_buf, 0, BUF_SIZE);
        bytes_recv = recv(sock, recv_buf, BUF_SIZE, 0);
        if (bytes_recv <= 0) {
            printf("Error receiving response\n");
            exit(1);
        }

        total_time += (double)bytes_recv / 1024.0;
        close(sock);
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
            printf("Error reconnecting to server\n");
            exit(1);
        }
    }

    avg_speed = total_time / NUM_REQUESTS;
    printf("Average speed: %.2f kB/s\n", avg_speed);

    return 0;
}