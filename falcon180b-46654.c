//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define SERVER_IP "speedtest.net"
#define SERVER_PORT 80

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in server_addr;
    char send_buffer[BUFFER_SIZE];
    char recv_buffer[BUFFER_SIZE];
    time_t start_time, end_time;
    double elapsed_time;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        printf("Error: Could not create socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error: Could not connect to server\n");
        exit(1);
    }

    time(&start_time);

    while (1) {
        sprintf(send_buffer, "GET / HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", SERVER_IP);
        n = send(sockfd, send_buffer, strlen(send_buffer), 0);

        if (n <= 0) {
            printf("Error: Could not send request\n");
            break;
        }

        n = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);

        if (n <= 0) {
            printf("Error: Could not receive response\n");
            break;
        }

        close(sockfd);

        time(&end_time);
        elapsed_time = difftime(end_time, start_time);

        printf("Response received in %.2lf seconds\n", elapsed_time);
        break;
    }

    return 0;
}