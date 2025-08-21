//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int bytes_received;
    int i;
    int signal_strength;

    if (argc!= 3) {
        printf("Usage:./program SSID PASSWORD\n");
        return 0;
    }

    strcpy(server_addr.sin_zero, "");
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Failed to create socket\n");
        return 0;
    }

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Failed to connect to server\n");
        return 0;
    }

    strcpy(buffer, "GET / HTTP/1.1\r\n");
    strcat(buffer, "Host: www.google.com\r\n");
    strcat(buffer, "Connection: close\r\n\r\n");

    send(sock, buffer, strlen(buffer), 0);

    bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);
    if (bytes_received <= 0) {
        printf("Failed to receive data from server\n");
        return 0;
    }

    for (i = 0; i < bytes_received; i++) {
        if (buffer[i] == '-') {
            signal_strength = signal_strength - 1;
        } else if (buffer[i] == '+') {
            signal_strength = signal_strength + 1;
        }
    }

    printf("Signal strength: %d\n", signal_strength);

    close(sock);
    return 0;
}