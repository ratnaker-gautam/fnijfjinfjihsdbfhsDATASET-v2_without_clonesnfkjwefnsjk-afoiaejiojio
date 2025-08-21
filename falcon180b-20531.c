//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define SERVER_PORT 8080
#define SERVER_IP "speedtest.net"
#define BUFFER_SIZE 1024*1024*10

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char *message = "GET /speedtest HTTP/1.1\r\nHost: speedtest.net\r\nConnection: close\r\n\r\n";
    char response[BUFFER_SIZE];
    int bytes_received;
    double start_time, end_time, elapsed_time;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    start_time = clock();
    send(sock, message, strlen(message), 0);
    bytes_received = recv(sock, response, BUFFER_SIZE, 0);
    end_time = clock();

    if (bytes_received <= 0) {
        printf("Error receiving response\n");
        exit(1);
    }

    elapsed_time = (end_time - start_time) / (double)CLOCKS_PER_SEC;
    printf("Elapsed time: %lf seconds\n", elapsed_time);
    printf("Received %d bytes of data\n", bytes_received);

    close(sock);
    return 0;
}