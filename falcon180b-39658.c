//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_WIRELESS_NETWORKS 10
#define MAX_SSID_LENGTH 32
#define MIN_RSSI_VALUE -100
#define MAX_RSSI_VALUE 0

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int rssi;
} wireless_network_t;

void get_wireless_networks(wireless_network_t *networks) {
    FILE *fp;
    char line[64];
    int count = 0;

    fp = popen("iwlist scan", "r");
    if (fp == NULL) {
        printf("Error: Failed to execute iwlist scan.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strstr(line, "ESSID:")) {
            strcpy(networks[count].ssid, strtok(line, " "));
            networks[count].rssi = atoi(strtok(NULL, " "));
            count++;
        }
    }

    pclose(fp);
}

void sort_wireless_networks(wireless_network_t *networks) {
    int i, j;
    wireless_network_t temp;

    for (i = 0; i < MAX_WIRELESS_NETWORKS - 1; i++) {
        for (j = i + 1; j < MAX_WIRELESS_NETWORKS; j++) {
            if (networks[i].rssi < networks[j].rssi) {
                temp = networks[i];
                networks[i] = networks[j];
                networks[j] = temp;
            }
        }
    }
}

void print_wireless_networks(wireless_network_t *networks) {
    int i;

    printf("Wireless Networks:\n");
    for (i = 0; i < MAX_WIRELESS_NETWORKS; i++) {
        if (networks[i].rssi >= MIN_RSSI_VALUE) {
            printf("%s (%d dBm)\n", networks[i].ssid, networks[i].rssi);
        }
    }
}

int main() {
    wireless_network_t networks[MAX_WIRELESS_NETWORKS];

    get_wireless_networks(networks);
    sort_wireless_networks(networks);
    print_wireless_networks(networks);

    return 0;
}