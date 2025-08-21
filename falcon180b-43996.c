//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define SERVER_ADDR "speedtest.net"
#define SERVER_PORT 80

int main() {
    int sock = 0;
    struct sockaddr_in server_addr;
    char send_buffer[BUFFER_SIZE];
    char recv_buffer[BUFFER_SIZE + 1] = {0};
    long int start_time, end_time;
    double elapsed_time;
    int bytes_sent, bytes_recv;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_ADDR, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        close(sock);
        exit(1);
    }

    start_time = time(NULL);
    sprintf(send_buffer, "GET / HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", SERVER_ADDR);
    bytes_sent = send(sock, send_buffer, strlen(send_buffer), 0);
    if (bytes_sent == -1) {
        printf("Error sending request\n");
        close(sock);
        exit(1);
    }

    bytes_recv = 0;
    while ((bytes_recv < BUFFER_SIZE) && (recv(sock, recv_buffer + bytes_recv, BUFFER_SIZE - bytes_recv, 0) > 0)) {
        bytes_recv += strlen(recv_buffer + bytes_recv);
    }

    close(sock);

    end_time = time(NULL);
    elapsed_time = difftime(end_time, start_time);
    printf("Elapsed time: %.2f seconds\n", elapsed_time);
    printf("Bytes received: %d\n", bytes_recv);

    return 0;
}