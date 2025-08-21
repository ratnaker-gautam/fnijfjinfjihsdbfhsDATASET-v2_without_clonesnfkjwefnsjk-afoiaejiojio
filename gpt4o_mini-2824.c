//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NETWORKS 100
#define SSID_LENGTH 32
#define STRENGTH_LENGTH 16

typedef struct {
    char ssid[SSID_LENGTH];
    char strength[STRENGTH_LENGTH];
} WiFiNetwork;

void parse_wifi_networks(const char *buffer, WiFiNetwork *networks, int *count) {
    char *line = strtok(buffer, "\n");
    *count = 0;

    while (line != NULL && *count < MAX_NETWORKS) {
        char *ssid = strtok(line, " ");
        char *strength = strtok(NULL, " ");
        
        if (ssid != NULL && strength != NULL) {
            strncpy(networks[*count].ssid, ssid, SSID_LENGTH);
            strncpy(networks[*count].strength, strength, STRENGTH_LENGTH);
            (*count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void display_networks(WiFiNetwork *networks, int count) {
    printf("%-32s %-16s\n", "SSID", "Signal Strength");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-32s %-16s\n", networks[i].ssid, networks[i].strength);
    }
}

void analyze_signal_strengths(WiFiNetwork *networks, int count) {
    int strong = 0, weak = 0;
    
    for (int i = 0; i < count; i++) {
        int strength_value = atoi(networks[i].strength);
        if (strength_value > -70) {
            strong++;
        } else {
            weak++;
        }
    }

    printf("\nAnalysis of Signal Strengths:\n");
    printf("Strong Signals (above -70 dBm): %d\n", strong);
    printf("Weak Signals (below -70 dBm): %d\n", weak);
}

void get_wifi_signal_strength() {
    char buffer[1024];
    WiFiNetwork networks[MAX_NETWORKS];
    int count = 0;

    FILE *fp = popen("nmcli -f SSID,SIGNAL dev wifi", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    size_t index = 0;
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        index += strlen(buffer);
    }
    pclose(fp);

    parse_wifi_networks(buffer, networks, &count);
    
    display_networks(networks, count);
    analyze_signal_strengths(networks, count);
}

int main() {
    printf("Wi-Fi Signal Strength Analyzer\n");
    printf("==============================\n");
    
    get_wifi_signal_strength();
    
    return 0;
}