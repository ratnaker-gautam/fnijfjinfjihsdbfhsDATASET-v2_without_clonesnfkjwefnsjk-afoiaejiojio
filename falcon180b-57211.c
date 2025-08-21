//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/time.h>
#include <sys/select.h>
#include <time.h>

#define MAX_DATA_SIZE 1024
#define MAX_SSID_SIZE 32

typedef struct {
    char ssid[MAX_SSID_SIZE];
    int rssi;
    int channel;
} wifi_info;

int main(int argc, char **argv) {
    int sock, ret;
    struct sockaddr_in server;
    char *hostname = "192.168.1.1";
    wifi_info wifi_list[10];
    int num_wifi = 0;
    int i;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Failed to create socket\n");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(80);
    inet_pton(AF_INET, hostname, &server.sin_addr);

    ret = connect(sock, (struct sockaddr *)&server, sizeof(server));
    if (ret == -1) {
        printf("Failed to connect to server\n");
        exit(1);
    }

    while (1) {
        ret = recv(sock, (char *)&num_wifi, sizeof(num_wifi), 0);
        if (ret == -1) {
            printf("Failed to receive data\n");
            exit(1);
        }

        for (i = 0; i < num_wifi; i++) {
            ret = recv(sock, (char *)&wifi_list[i], sizeof(wifi_info), 0);
            if (ret == -1) {
                printf("Failed to receive data\n");
                exit(1);
            }

            printf("SSID: %s\n", wifi_list[i].ssid);
            printf("RSSI: %d\n", wifi_list[i].rssi);
            printf("Channel: %d\n\n", wifi_list[i].channel);
        }
    }

    close(sock);
    return 0;
}