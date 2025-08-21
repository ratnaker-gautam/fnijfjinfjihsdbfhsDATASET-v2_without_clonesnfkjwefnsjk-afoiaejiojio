//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SSID_LENGTH 32
#define MAX_PASSWORD_LENGTH 64
#define MAX_SCAN_RESULTS 10

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength;
} wifi_network;

void scan_for_networks(wifi_network *networks, int *num_networks) {
    FILE *fp;
    char line[1024];
    char *token;
    int count = 0;

    fp = popen("iwlist scan", "r");
    if (fp == NULL) {
        printf("Error: Failed to scan for Wi-Fi networks.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (count >= MAX_SCAN_RESULTS) {
            break;
        }

        token = strtok(line, " \t\r\n");
        if (token == NULL || strcmp(token, "Cell")!= 0) {
            continue;
        }

        networks[count].ssid[0] = '\0';
        strncat(networks[count].ssid, token + 5, MAX_SSID_LENGTH - 1);
        networks[count].signal_strength = atoi(strtok(NULL, " \t\r\n"));
        count++;
    }

    pclose(fp);
    *num_networks = count;
}

void print_networks(wifi_network *networks, int num_networks) {
    printf("Wi-Fi networks found:\n");
    for (int i = 0; i < num_networks; i++) {
        printf("%d. %s (%d)\n", i + 1, networks[i].ssid, networks[i].signal_strength);
    }
}

int main() {
    wifi_network networks[MAX_SCAN_RESULTS];
    int num_networks;

    scan_for_networks(networks, &num_networks);
    print_networks(networks, num_networks);

    return 0;
}