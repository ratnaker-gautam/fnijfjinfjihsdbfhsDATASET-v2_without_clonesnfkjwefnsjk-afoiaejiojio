//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NETWORKS 100
#define SSID_LENGTH 32
#define SIGNAL_LENGTH 8
#define COMMAND_BUFFER 256

typedef struct {
    char ssid[SSID_LENGTH];
    int signal_strength; // in dBm
} Network;

void clear_buffer() {
    while (getchar() != '\n');
}

void parse_signal_strength(char* line, Network* network) {
    char* token = strtok(line, "\t");
    if (token != NULL) {
        strncpy(network->ssid, token, SSID_LENGTH);
        token = strtok(NULL, "\t");
        if (token != NULL) {
            network->signal_strength = atoi(token);
        }
    }
}

void display_networks(Network* networks, int count) {
    printf("\n=============================\n");
    printf("      Wi-Fi Signal Strength    \n");
    printf("=============================\n");
    printf("%-30s %s\n", "SSID", "Signal Strength (dBm)");
    printf("=============================\n");
    for (int i = 0; i < count; i++) {
        if (networks[i].signal_strength != 0) {
            printf("%-30s %d dBm\n", networks[i].ssid, networks[i].signal_strength);
        }
    }
    printf("=============================\n");
}

void analyze_signal_strength(Network* networks, int count) {
    int best_signal = -100;
    int worst_signal = 0;
    char* best_ssid = NULL;
    char* worst_ssid = NULL;

    for (int i = 0; i < count; i++) {
        if (networks[i].signal_strength > best_signal) {
            best_signal = networks[i].signal_strength;
            best_ssid = networks[i].ssid;
        }
        if (networks[i].signal_strength < worst_signal) {
            worst_signal = networks[i].signal_strength;
            worst_ssid = networks[i].ssid;
        }
    }

    printf("\nBest Signal Strength: %s with %d dBm\n", best_ssid, best_signal);
    printf("Worst Signal Strength: %s with %d dBm\n", worst_ssid, worst_signal);
}

void scan_networks(Network* networks) {
    char command[COMMAND_BUFFER];
    snprintf(command, sizeof(command), "iwlist wlan0 scan | grep \"ESSID\\|Signal\" > temp.txt");
    system(command);
    
    FILE *file = fopen("temp.txt", "r");
    if (!file) {
        perror("Error opening temp file");
        exit(EXIT_FAILURE);
    }

    char line[COMMAND_BUFFER]; 
    int count = 0; 

    while (fgets(line, sizeof(line), file) && count < MAX_NETWORKS) {
        if (strstr(line, "ESSID") != NULL) {
            parse_signal_strength(line, &networks[count]);
            count++;
        }
    }

    fclose(file);
    remove("temp.txt");
}

int main() {
    Network networks[MAX_NETWORKS] = {0};
    int count = 0;

    printf("====================================\n");
    printf("  Welcome to Signal Strength Analyzer \n");
    printf("====================================\n");
    printf("Scanning for Wi-Fi networks...\n");

    scan_networks(networks);
    display_networks(networks, MAX_NETWORKS);
    analyze_signal_strength(networks, MAX_NETWORKS);

    printf("\nPress Enter to exit...");
    clear_buffer();
    
    return 0;
}