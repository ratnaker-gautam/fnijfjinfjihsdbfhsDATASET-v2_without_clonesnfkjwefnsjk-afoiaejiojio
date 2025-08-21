//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 8080
#define SERVER_IP "192.168.1.1"

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char send_buffer[BUFFER_SIZE];
    char recv_buffer[BUFFER_SIZE];
    int opt = 1;
    int bytes_sent, bytes_recv;
    double start_time, end_time;
    double total_time;
    int i;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        error_handling("socket failed");
        exit(1);
    }

    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        error_handling("setsockopt");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("connect failed");
        exit(1);
    }

    for (i = 0; i < 5; i++) {
        sprintf(send_buffer, "GET /speedtest.php?test=%d HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", i + 1, SERVER_IP);
        bytes_sent = send(sock, send_buffer, strlen(send_buffer), 0);

        if (bytes_sent <= 0) {
            error_handling("send failed");
            exit(1);
        }

        memset(recv_buffer, 0, BUFFER_SIZE);
        bytes_recv = recv(sock, recv_buffer, BUFFER_SIZE, 0);

        if (bytes_recv <= 0) {
            error_handling("recv failed");
            exit(1);
        }

        printf("Test %d: %s\n", i + 1, recv_buffer);
    }

    close(sock);

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}