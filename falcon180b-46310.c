//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define SERVER_IP "speedtest.net"
#define SERVER_PORT 80

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buf[BUFFER_SIZE], recv_buf[BUFFER_SIZE];
    clock_t start_t, end_t;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    start_t = clock();

    while ((n = read(sockfd, recv_buf, BUFFER_SIZE)) > 0) {
        write(1, recv_buf, n);
    }

    end_t = clock();

    double elapsed_time = (double)(end_t - start_t) / CLOCKS_PER_SEC;
    double speed = (double)n / elapsed_time;

    printf("Speed: %.2f bytes/second\n", speed);

    close(sockfd);

    return 0;
}