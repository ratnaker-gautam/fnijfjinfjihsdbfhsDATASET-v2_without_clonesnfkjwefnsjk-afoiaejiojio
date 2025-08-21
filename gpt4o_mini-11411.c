//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_OUTPUT 1024
#define MAX_NETWORKS 100

typedef struct {
    char ssid[32];
    char mac[18];
    int signal_level;
} Network;

void parse_output(const char *output, Network networks[], int *network_count) {
    char *line = strtok(output, "\n");
    int count = 0;

    while (line != NULL && count < MAX_NETWORKS) {
        if (strstr(line, "ESSID:") != NULL) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[count].ssid);
        }
        if (strstr(line, "Address:") != NULL) {
            sscanf(line, " Address: %s", networks[count].mac);
        }
        if (strstr(line, "Signal level=") != NULL) {
            sscanf(line, " Signal level=%d", &networks[count].signal_level);
            count++;
        }
        line = strtok(NULL, "\n");
    }
    *network_count = count;
}

void print_networks(Network networks[], int network_count) {
    printf("Available Wi-Fi Networks:\n");
    printf("%-32s %-18s %s\n", "SSID", "MAC Address", "Signal Level");
    printf("------------------------------------------------------------\n");
    
    for (int i = 0; i < network_count; i++) {
        printf("%-32s %-18s %d dBm\n", networks[i].ssid, networks[i].mac, networks[i].signal_level);
    }
}

void scan_networks() {
    FILE *fp;
    char output[MAX_OUTPUT];
    Network networks[MAX_NETWORKS];
    int network_count = 0;

    fp = popen("sudo iwlist scan 2>/dev/null", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    char full_output[MAX_OUTPUT * 10] = "";
    while (fgets(output, sizeof(output), fp) != NULL) {
        strcat(full_output, output);
    }
    
    pclose(fp);
    parse_output(full_output, networks, &network_count);
    print_networks(networks, network_count);
}

int main() {
    scan_networks();
    return 0;
}