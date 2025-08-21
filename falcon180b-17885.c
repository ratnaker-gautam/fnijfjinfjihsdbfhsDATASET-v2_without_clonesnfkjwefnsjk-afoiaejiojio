//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 8080
#define SERVER_IP "speedtest.net"

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char sendData[BUFFER_SIZE], recvData[BUFFER_SIZE];
    double start_time, end_time;
    double elapsed_time;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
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

    start_time = clock();
    send(sockfd, "GET /speedtest HTTP/1.1\r\nHost: speedtest.net\r\nConnection: close\r\n\r\n", strlen("GET /speedtest HTTP/1.1\r\nHost: speedtest.net\r\nConnection: close\r\n\r\n"), 0);

    while ((n = read(sockfd, recvData, BUFFER_SIZE)) > 0) {
        recvData[n] = '\0';
        printf("%s", recvData);
    }

    end_time = clock();
    elapsed_time = (end_time - start_time) / (double) CLOCKS_PER_SEC;

    printf("\nElapsed time: %.2f seconds\n", elapsed_time);

    close(sockfd);
    return 0;
}