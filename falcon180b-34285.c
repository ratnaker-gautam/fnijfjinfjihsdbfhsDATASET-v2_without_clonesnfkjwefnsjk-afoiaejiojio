//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER "speedtest.net"
#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd, n;
    char send_buffer[BUFFER_SIZE], recv_buffer[BUFFER_SIZE];
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER);
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(EXIT_FAILURE);
    }

    while (1) {
        memset(send_buffer, 0, BUFFER_SIZE);
        sprintf(send_buffer, "GET / HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", SERVER);

        if (send(sockfd, send_buffer, strlen(send_buffer), 0) < 0) {
            printf("Error sending request\n");
            exit(EXIT_FAILURE);
        }

        memset(recv_buffer, 0, BUFFER_SIZE);
        n = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);

        if (n <= 0) {
            printf("Error receiving response\n");
            exit(EXIT_FAILURE);
        }

        printf("%.*s", n, recv_buffer);
    }

    close(sockfd);

    return 0;
}