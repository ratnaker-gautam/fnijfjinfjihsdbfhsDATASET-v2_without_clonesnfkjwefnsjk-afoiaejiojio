//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_DATA_SIZE 1024
#define PORT "3490"

typedef struct {
    char ssid[32];
    int signal_strength;
} wifi_data_t;

int main(int argc, char *argv[]) {
    int sock = -1;
    struct sockaddr_in server_addr;
    char recv_buffer[MAX_DATA_SIZE];
    wifi_data_t wifi_data;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(PORT));
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    while (1) {
        memset(recv_buffer, 0, MAX_DATA_SIZE);
        if (recv(sock, recv_buffer, MAX_DATA_SIZE, 0) == -1) {
            printf("Error receiving data\n");
            exit(1);
        }

        printf("Received data: %s\n", recv_buffer);

        if (strcmp(recv_buffer, "WIFI_DATA") == 0) {
            memset(&wifi_data, 0, sizeof(wifi_data));
            if (recv(sock, &wifi_data, sizeof(wifi_data), 0) == -1) {
                printf("Error receiving wifi data\n");
                exit(1);
            }

            printf("SSID: %s\n", wifi_data.ssid);
            printf("Signal Strength: %d\n", wifi_data.signal_strength);
        }
    }

    close(sock);
    exit(0);
}