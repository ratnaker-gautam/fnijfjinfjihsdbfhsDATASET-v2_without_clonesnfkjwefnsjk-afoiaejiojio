//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: enthusiastic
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

int main(int argc, char **argv) {
    int sockfd;
    struct sockaddr_in server_addr;
    char *request = "GET /speedtest HTTP/1.1\r\nHost: speedtest.net\r\nConnection: close\r\n\r\n";
    char response[BUFFER_SIZE];
    long int start_time, end_time;
    double elapsed_time;
    int bytes_received;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    start_time = time(NULL);
    send(sockfd, request, strlen(request), 0);
    bytes_received = recv(sockfd, response, BUFFER_SIZE, 0);
    end_time = time(NULL);

    if (bytes_received <= 0) {
        printf("Error receiving response from server\n");
        exit(1);
    }

    close(sockfd);

    elapsed_time = difftime(end_time, start_time);
    printf("Elapsed time: %.2lf seconds\n", elapsed_time);
    printf("Bytes received: %d\n", bytes_received);

    return 0;
}