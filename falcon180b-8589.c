//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define SERVER "speedtest.net"
#define PORT 80
#define BUFFER_SIZE 1024
#define NUM_REQUESTS 10

int main() {
    int sock;
    struct sockaddr_in server;
    char buffer[BUFFER_SIZE];
    double total_time = 0.0;
    double avg_speed = 0.0;

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    if (inet_pton(AF_INET, SERVER, &server.sin_addr) <= 0) {
        printf("Invalid server address\n");
        exit(1);
    }

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    for (int i = 0; i < NUM_REQUESTS; i++) {
        sprintf(buffer, "GET / HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", SERVER);
        send(sock, buffer, strlen(buffer), 0);

        char response[BUFFER_SIZE];
        memset(response, 0, BUFFER_SIZE);
        int bytes_received = 0;

        while ((bytes_received = recv(sock, response + bytes_received, BUFFER_SIZE - bytes_received, 0)) > 0) {
            total_time += (double)bytes_received / 1024.0;
        }

        close(sock);
        sock = socket(AF_INET, SOCK_STREAM, 0);
        server.sin_family = AF_INET;
        server.sin_port = htons(PORT);
        if (inet_pton(AF_INET, SERVER, &server.sin_addr) <= 0) {
            printf("Invalid server address\n");
            exit(1);
        }

        if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
            printf("Error connecting to server\n");
            exit(1);
        }
    }

    avg_speed = total_time / NUM_REQUESTS;
    printf("Average internet speed: %.2f kbps\n", avg_speed);

    return 0;
}