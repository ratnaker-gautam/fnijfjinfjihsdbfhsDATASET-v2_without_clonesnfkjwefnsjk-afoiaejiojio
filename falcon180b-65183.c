//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>
#include <math.h>

#define SERVER_IP "speedtest.net"
#define SERVER_PORT 80
#define BUFFER_SIZE 1024
#define NUM_REQUESTS 10
#define TIMEOUT 5

// Function to calculate the time difference between two struct timespecs
double timediff(struct timespec start, struct timespec end) {
    double diff_sec = end.tv_sec - start.tv_sec;
    double diff_nsec = end.tv_nsec - start.tv_nsec;
    return diff_sec + diff_nsec * 1e-9;
}

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char request[50] = "GET / HTTP/1.1\r\nHost: speedtest.net\r\nConnection: close\r\n\r\n";
    char response[BUFFER_SIZE];
    double total_time = 0;
    double avg_speed = 0;

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < NUM_REQUESTS; i++) {
        struct timespec start, end;
        clock_gettime(CLOCK_MONOTONIC, &start);
        send(sock, request, strlen(request), 0);
        int bytes_received = 0;
        while (bytes_received < BUFFER_SIZE) {
            int num_bytes = recv(sock, response + bytes_received, BUFFER_SIZE - bytes_received, 0);
            if (num_bytes <= 0) {
                break;
            }
            bytes_received += num_bytes;
        }
        response[bytes_received] = '\0';
        clock_gettime(CLOCK_MONOTONIC, &end);
        double time_diff = timediff(start, end);
        total_time += time_diff;
    }

    avg_speed = (double)BUFFER_SIZE / (total_time / NUM_REQUESTS);
    printf("Average internet speed: %.2f bytes/second\n", avg_speed);

    close(sock);
    return 0;
}