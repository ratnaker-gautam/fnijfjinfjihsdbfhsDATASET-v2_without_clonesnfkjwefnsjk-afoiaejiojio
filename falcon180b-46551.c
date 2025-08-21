//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define SERVER_PORT 8080
#define SERVER_IP "speedtest.net"
#define BUFFER_SIZE 1024
#define NUM_REQUESTS 5
#define TIMEOUT 5

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server;
    char send_data[BUFFER_SIZE];
    char recv_data[BUFFER_SIZE];
    int bytes_sent, bytes_recv;
    double total_time;
    double avg_speed;
    int i;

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
        return 1;
    }

    for (i = 0; i < NUM_REQUESTS; i++) {
        memset(send_data, 'A', BUFFER_SIZE);
        send_data[BUFFER_SIZE - 1] = '\0';
        send(sock, send_data, BUFFER_SIZE, 0);

        memset(recv_data, 0, BUFFER_SIZE);
        bytes_recv = recv(sock, recv_data, BUFFER_SIZE, 0);
        if (bytes_recv <= 0) {
            printf("Error receiving data\n");
            return 1;
        }

        total_time += (double)bytes_recv / (double)BUFFER_SIZE;
        usleep(100000); // Wait for 100ms before sending next request
    }

    avg_speed = total_time / (double)NUM_REQUESTS;
    printf("Average speed: %.2f Mbps\n", avg_speed);

    close(sock);
    return 0;
}