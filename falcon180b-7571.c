//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define SERVER_ADDR "speedtest.net"
#define SERVER_PORT 80

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    double start_time, end_time;
    double elapsed_time;
    double speed;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_ADDR, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    start_time = time(NULL);
    while (1) {
        n = read(sockfd, buffer, BUFFER_SIZE);
        if (n <= 0) {
            break;
        }
        write(1, buffer, n);
    }
    end_time = time(NULL);

    elapsed_time = difftime(end_time, start_time);
    speed = (double)BUFFER_SIZE / elapsed_time;

    printf("Internet speed: %.2f kbps\n", speed / 1024);

    close(sockfd);
    return 0;
}