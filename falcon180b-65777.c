//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define SERVER "speedtest.net"
#define PORT 8080
#define BUFFER_SIZE 1024

void error_handling(char *message);

int main(void) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buffer[BUFFER_SIZE];
    char recv_buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        error_handling("socket failed");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error_handling("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to %s:%d\n", SERVER, PORT);

    while (1) {
        memset(send_buffer, 'A', BUFFER_SIZE);
        memset(recv_buffer, 'B', BUFFER_SIZE);

        n = send(sockfd, send_buffer, BUFFER_SIZE, 0);
        if (n < 0) {
            error_handling("send failed");
            exit(EXIT_FAILURE);
        }

        n = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
        if (n < 0) {
            error_handling("recv failed");
            exit(EXIT_FAILURE);
        }

        printf("Received %d bytes from server\n", n);
        printf("Sent %d bytes to server\n", n);
    }

    close(sockfd);
    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}