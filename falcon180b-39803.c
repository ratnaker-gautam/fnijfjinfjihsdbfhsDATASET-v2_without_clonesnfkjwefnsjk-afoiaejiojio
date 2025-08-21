//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAX_SSID_LEN 32
#define MAX_BSSID_LEN 18
#define MAX_SCAN_RESULT_NUM 100

struct scan_result {
    char ssid[MAX_SSID_LEN];
    char bssid[MAX_BSSID_LEN];
    int signal_strength;
};

void *scan_thread(void *arg) {
    int sock = *(int *)arg;

    char buffer[1024];
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        recv(sock, buffer, sizeof(buffer), 0);

        char *token = strtok(buffer, "\n");
        if (token == NULL)
            continue;

        struct scan_result result;
        sscanf(token, "SSID: %s BSSID: %s RSSI: %d", result.ssid, result.bssid, &result.signal_strength);

        printf("SSID: %s\nBSSID: %s\nSignal Strength: %d\n", result.ssid, result.bssid, result.signal_strength);
    }

    return NULL;
}

int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    int opt = 1;
    setsockopt(sock, SOL_SOCKET, SO_BROADCAST, &opt, sizeof(opt));

    char command[100];
    sprintf(command, "iw dev wlan0 scan");

    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        printf("Error executing command\n");
        return 1;
    }

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, scan_thread, (void *)&sock);

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fp)!= NULL) {
        if (strstr(buffer, "SSID")!= NULL) {
            printf("Scanning...\n");
        }
    }

    pthread_join(thread_id, NULL);

    return 0;
}