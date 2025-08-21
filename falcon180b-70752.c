//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_WIFI_NETWORKS 10
#define BUFFER_SIZE 1024

struct wifi_network {
    char ssid[32];
    int signal_strength;
};

int num_networks = 0;
struct wifi_network networks[MAX_WIFI_NETWORKS];

void *scan_thread(void *arg) {
    int sock = *(int *)arg;

    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0) {
            break;
        }

        char *ssid_start = strstr(buffer, "SSID:");
        if (ssid_start!= NULL) {
            char *ssid_end = strstr(ssid_start, "\r");
            if (ssid_end!= NULL) {
                int ssid_len = ssid_end - ssid_start;
                strncpy(networks[num_networks].ssid, ssid_start + 5, ssid_len - 5);
                networks[num_networks].signal_strength = atoi(strstr(buffer, "signal:") + 7);
                num_networks++;
            }
        }
    }

    close(sock);
    return NULL;
}

int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    char buffer[BUFFER_SIZE];
    snprintf(buffer, BUFFER_SIZE, "iwlist wlan0 scan");

    FILE *fp = popen(buffer, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error executing iwlist command\n");
        return 1;
    }

    char line[BUFFER_SIZE];
    while (fgets(line, BUFFER_SIZE, fp)!= NULL) {
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, scan_thread, &sock);
    }

    pclose(fp);

    while (num_networks == 0) {
        usleep(100000);
    }

    for (int i = 0; i < num_networks; i++) {
        printf("SSID: %s, Signal Strength: %d\n", networks[i].ssid, networks[i].signal_strength);
    }

    return 0;
}