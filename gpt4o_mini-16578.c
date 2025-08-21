//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INTERFACES 10
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[32];
    int signal_strength;
} WifiNetwork;

void list_networks(WifiNetwork networks[], int *count);
int parse_signal_strength(const char* line);
void print_networks(WifiNetwork networks[], int count);
void sort_networks_by_signal(WifiNetwork networks[], int count);

int main() {
    WifiNetwork networks[MAX_INTERFACES];
    int network_count = 0;

    list_networks(networks, &network_count);
    
    if (network_count > 0) {
        sort_networks_by_signal(networks, network_count);
        print_networks(networks, network_count);
    } else {
        printf("No Wi-Fi networks found.\n");
    }

    return 0;
}

void list_networks(WifiNetwork networks[], int *count) {
    FILE *fp;
    char buffer[BUFFER_SIZE];

    fp = popen("nmcli -t -f SSID,SIGNAL dev wifi", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (*count >= MAX_INTERFACES) {
            break; // Avoid buffer overflow
        }
        char *ssid = strtok(buffer, ":");
        char *signal = strtok(NULL, "\n");

        if (ssid != NULL && signal != NULL) {
            strncpy(networks[*count].ssid, ssid, sizeof(networks[*count].ssid));
            networks[*count].signal_strength = parse_signal_strength(signal);
            (*count)++;
        }
    }
    pclose(fp);
}

int parse_signal_strength(const char* line) {
    return atoi(line);
}

void print_networks(WifiNetwork networks[], int count) {
    printf("%-32s %s\n", "SSID", "Signal Strength (dBm)");
    printf("-------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-32s %d\n", networks[i].ssid, networks[i].signal_strength);
    }
    printf("\n");
}

void sort_networks_by_signal(WifiNetwork networks[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (networks[j].signal_strength < networks[j + 1].signal_strength) {
                WifiNetwork temp = networks[j];
                networks[j] = networks[j + 1];
                networks[j + 1] = temp;
            }
        }
    }
}