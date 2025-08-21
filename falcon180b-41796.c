//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define SERVER "speedtest.net"
#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buffer[BUFFER_SIZE];
    char recv_buffer[BUFFER_SIZE];
    double start_time, end_time;
    double elapsed_time;
    unsigned long bytes_sent, bytes_recv;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    bytes_sent = 0;
    while (bytes_sent < BUFFER_SIZE) {
        n = send(sockfd, send_buffer, BUFFER_SIZE - bytes_sent, 0);
        if (n <= 0) {
            printf("Error sending data\n");
            exit(1);
        }
        bytes_sent += n;
    }

    bytes_recv = 0;
    start_time = time(NULL);
    while (bytes_recv < BUFFER_SIZE) {
        n = recv(sockfd, recv_buffer, BUFFER_SIZE - bytes_recv, 0);
        if (n <= 0) {
            printf("Error receiving data\n");
            exit(1);
        }
        bytes_recv += n;
    }

    end_time = time(NULL);
    elapsed_time = end_time - start_time;
    printf("Elapsed time: %.2f seconds\n", elapsed_time);

    close(sockfd);
    return 0;
}