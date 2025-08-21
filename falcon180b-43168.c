//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_IP "speedtest.net"
#define SERVER_PORT 80
#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in serveraddr;
    char sendbuf[BUFFER_SIZE];
    char recvbuf[BUFFER_SIZE];
    int n;
    double start_time, end_time, elapsed_time;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &serveraddr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    start_time = elapsed_time = 0.0;
    while (elapsed_time < 5.0) {
        send(sockfd, "GET /speedtest HTTP/1.1\r\nHost: speedtest.net\r\nConnection: close\r\n\r\n", strlen("GET /speedtest HTTP/1.1\r\nHost: speedtest.net\r\nConnection: close\r\n\r\n"), 0);
        n = recv(sockfd, recvbuf, BUFFER_SIZE, 0);
        if (n > 0) {
            recvbuf[n] = '\0';
            printf("%s", recvbuf);
        }
        end_time = elapsed_time + (double)n / (double)BUFFER_SIZE;
        elapsed_time = end_time;
    }

    close(sockfd);

    return 0;
}