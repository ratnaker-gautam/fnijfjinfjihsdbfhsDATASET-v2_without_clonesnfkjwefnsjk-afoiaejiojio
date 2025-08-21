//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>

#define MAX_NETWORKS 50
#define MAX_SSID_LEN 32
#define MAX_SIGNAL_LEN 8

typedef struct {
    char ssid[MAX_SSID_LEN];
    char signal[MAX_SIGNAL_LEN];
} Network;

void trim_whitespace(char *str) {
    char *end;

    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    end[1] = '\0';
}

void parse_output(char *line, Network *networks, int *count) {
    if (strstr(line, "ESSID:")) {
        char *ssid_start = strstr(line, "ESSID:\"") + 8;
        char *ssid_end = strstr(ssid_start, "\"");
        if (ssid_end) {
            strncpy(networks[*count].ssid, ssid_start, ssid_end - ssid_start);
            networks[*count].ssid[ssid_end - ssid_start] = '\0';
            trim_whitespace(networks[*count].ssid);
        }
    } else if (strstr(line, "Signal:")) {
        char *signal_start = strstr(line, "Signal:") + 7;
        char *signal_end = strstr(signal_start, "dBm");
        if (signal_end) {
            strncpy(networks[*count].signal, signal_start, signal_end - signal_start);
            networks[*count].signal[signal_end - signal_start] = '\0';
            trim_whitespace(networks[*count].signal);
            (*count)++;
        }
    }
}

void display_networks(Network *networks, int count) {
    printf("\n%-32s | %-8s\n", "SSID", "Signal (dBm)");
    printf("---------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-32s | %-8s\n", networks[i].ssid, networks[i].signal);
    }
}

void analyze_signal_strength() {
    FILE *fp;
    char buffer[512];
    Network networks[MAX_NETWORKS];
    int network_count = 0;

    // Execute iwlist command to scan for wireless networks
    fp = popen("sudo iwlist wlan0 scan 2>/dev/null", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (network_count < MAX_NETWORKS) {
            parse_output(buffer, networks, &network_count);
        }
    }

    pclose(fp);

    if (network_count > 0) {
        display_networks(networks, network_count);
    } else {
        printf("No Wi-Fi networks found!\n");
    }
}

int main(int argc, char *argv[]) {
    printf("Wi-Fi Signal Strength Analyzer\n");
    printf("Scanning for available networks...\n");
    analyze_signal_strength();
    return 0;
}