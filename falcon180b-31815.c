//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <time.h>

#define MAX_DATA_SIZE 1024
#define PORT 8080
#define SERVER_ADDRESS "127.0.0.1"
#define SERVER_PORT 8080

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char send_data[MAX_DATA_SIZE];
    char recv_data[MAX_DATA_SIZE];
    int n, ret;
    int opt = 1;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_ADDRESS);
    server_addr.sin_port = htons(SERVER_PORT);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        memset(send_data, 0, sizeof(send_data));
        memset(recv_data, 0, sizeof(recv_data));

        time_t now = time(NULL);
        struct tm *tm = localtime(&now);
        strftime(send_data, sizeof(send_data), "Current time: %Y-%m-%d %H:%M:%S\r\n", tm);

        n = send(sockfd, send_data, strlen(send_data), 0);
        if (n == -1) {
            perror("send");
            exit(EXIT_FAILURE);
        }

        n = recv(sockfd, recv_data, sizeof(recv_data), 0);
        if (n == -1) {
            perror("recv");
            exit(EXIT_FAILURE);
        }

        printf("Received data: %s", recv_data);
    }

    close(sockfd);
    return 0;
}