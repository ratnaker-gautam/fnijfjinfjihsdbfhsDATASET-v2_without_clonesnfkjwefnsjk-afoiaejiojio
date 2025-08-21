//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define SERVER_IP "speedtest.net"
#define SERVER_PORT 80
#define BUFFER_SIZE 1024
#define NUM_REQUESTS 10
#define WAIT_TIME 1

int main() {
    int sock;
    struct sockaddr_in server;
    char send_buf[BUFFER_SIZE];
    char recv_buf[BUFFER_SIZE];
    int bytes_sent, bytes_recv;
    double total_time;
    double avg_speed;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server.sin_addr);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        printf("Error connecting to server\n");
        close(sock);
        return 1;
    }

    for (int i = 0; i < NUM_REQUESTS; i++) {
        sprintf(send_buf, "GET / HTTP/1.1\r\nHost: %s\r\n\r\n", SERVER_IP);
        send(sock, send_buf, strlen(send_buf), 0);

        memset(recv_buf, 0, BUFFER_SIZE);
        bytes_recv = recv(sock, recv_buf, BUFFER_SIZE, 0);
        if (bytes_recv <= 0) {
            printf("Error receiving data\n");
            close(sock);
            return 1;
        }

        total_time += (double)bytes_recv / 1024;
    }

    avg_speed = total_time / NUM_REQUESTS;
    printf("Average internet speed: %.2f kbps\n", avg_speed);

    close(sock);
    return 0;
}