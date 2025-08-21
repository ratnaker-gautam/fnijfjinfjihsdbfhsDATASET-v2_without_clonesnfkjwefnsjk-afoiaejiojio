//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define BUF_SIZE 1024
#define SERVER_PORT 8080

void error_handling(char *message);
double get_current_time_in_seconds();

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char send_buf[BUF_SIZE], recv_buf[BUF_SIZE];
    int bytes_sent, bytes_recv;
    double start_time, end_time, elapsed_time;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        error_handling("socket creation failed");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error_handling("connection failed");
    }

    sprintf(send_buf, "GET / HTTP/1.1\r\nHost: localhost\r\nConnection: close\r\n\r\n");
    bytes_sent = send(sock, send_buf, strlen(send_buf), 0);
    if (bytes_sent <= 0) {
        error_handling("data send failed");
    }

    memset(recv_buf, 0, BUF_SIZE);
    bytes_recv = recv(sock, recv_buf, BUF_SIZE, 0);
    if (bytes_recv <= 0) {
        error_handling("data receive failed");
    }

    close(sock);

    start_time = get_current_time_in_seconds();
    system("ping -c 5 google.com");
    end_time = get_current_time_in_seconds();

    elapsed_time = end_time - start_time;

    printf("Internet speed test completed.\n");
    printf("Elapsed time: %.2f seconds\n", elapsed_time);

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}

double get_current_time_in_seconds() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}