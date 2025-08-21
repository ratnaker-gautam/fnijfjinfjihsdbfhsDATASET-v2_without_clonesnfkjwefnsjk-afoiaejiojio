//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 8080
#define NUM_REQUESTS 10
#define TIME_OUT 5

int main(int argc, char *argv[]) {
    int sockfd, bytes_received;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    double total_time = 0;
    double avg_speed = 0;

    if (argc!= 2) {
        printf("Usage: %s <server_ip>\n", argv[0]);
        return 1;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        close(sockfd);
        return 1;
    }

    for (int i = 0; i < NUM_REQUESTS; i++) {
        send(sockfd, "GET / HTTP/1.1\r\nHost: localhost\r\nConnection: close\r\n\r\n", strlen("GET / HTTP/1.1\r\nHost: localhost\r\nConnection: close\r\n\r\n"), 0);
        memset(buffer, 0, BUFFER_SIZE);
        bytes_received = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            printf("Error receiving data from server\n");
            close(sockfd);
            return 1;
        }
        total_time += (double)bytes_received / 1024;
        usleep(100000); // sleep for 100ms before sending next request
    }

    avg_speed = total_time / NUM_REQUESTS;
    printf("Average internet speed: %.2f kbps\n", avg_speed);

    close(sockfd);
    return 0;
}