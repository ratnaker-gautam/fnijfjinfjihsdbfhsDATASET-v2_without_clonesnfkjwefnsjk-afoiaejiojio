//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: energetic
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

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_data[BUFFER_SIZE], recv_data[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER);
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        memset(send_data, '0', BUFFER_SIZE);
        n = send(sockfd, send_data, BUFFER_SIZE, 0);

        if (n <= 0) {
            break;
        }

        memset(recv_data, '0', BUFFER_SIZE);
        n = recv(sockfd, recv_data, BUFFER_SIZE, 0);

        if (n <= 0) {
            break;
        }

        printf("%s", recv_data);
    }

    close(sockfd);

    return 0;
}