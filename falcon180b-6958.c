//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define SERVER "speedtest.net"
#define PORT 8080

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_data[BUFFER_SIZE], recv_data[BUFFER_SIZE];
    double start_time, end_time;
    double elapsed_time;
    long total_bytes_sent = 0, total_bytes_received = 0;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        printf("Error opening socket\n");
        exit(1);
    }

    memset(&serv_addr, '0', sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER);
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    start_time = time(0);

    while (1) {
        memset(send_data, '0', BUFFER_SIZE);
        memset(recv_data, '0', BUFFER_SIZE);

        n = send(sockfd, send_data, BUFFER_SIZE, 0);

        if (n < 0) {
            printf("Error sending data\n");
            exit(1);
        }

        total_bytes_sent += n;

        n = recv(sockfd, recv_data, BUFFER_SIZE, 0);

        if (n < 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        total_bytes_received += n;
    }

    end_time = time(0);

    elapsed_time = difftime(end_time, start_time);

    printf("Total bytes sent: %ld\n", total_bytes_sent);
    printf("Total bytes received: %ld\n", total_bytes_received);
    printf("Elapsed time: %lf seconds\n", elapsed_time);

    close(sockfd);

    return 0;
}