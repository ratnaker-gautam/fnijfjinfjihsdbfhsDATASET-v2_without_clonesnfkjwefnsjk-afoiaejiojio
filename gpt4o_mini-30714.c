//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD_LEN 128
#define MAX_BUFFER 1024
#define MAX_NETWORKS 50

typedef struct {
    char ssid[32];
    int signal_strength;
} Network;

void execCommand(const char *cmd, char *output) {
    FILE *fp;
    fp = popen(cmd, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }
    
    while (fgets(output, MAX_BUFFER, fp) != NULL) {}

    pclose(fp);
}

void parseNetworks(char *buffer, Network networks[], int *count) {
    char *line = strtok(buffer, "\n");
    *count = 0;

    while (line != NULL && *count < MAX_NETWORKS) {
        char *ssid_ptr = strstr(line, "ESSID:");
        char *signal_ptr = strstr(line, "Signal level=");

        if (ssid_ptr != NULL && signal_ptr != NULL) {
            sscanf(ssid_ptr + 6, "\"%[^\"]\"", networks[*count].ssid);
            sscanf(signal_ptr + 13, "%d", &networks[*count].signal_strength);
            (*count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void displayNetworks(Network networks[], int count) {
    printf("%-32s %-15s\n", "SSID", "Signal Strength (dBm)");
    printf("----------------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-32s %-15d\n", networks[i].ssid, networks[i].signal_strength);
    }
}

int main() {
    char command[MAX_CMD_LEN] = "iwconfig 2>/dev/null | grep -E 'ESSID:|Signal level='";
    char output[MAX_BUFFER] = "";
    Network networks[MAX_NETWORKS];
    int network_count = 0;

    execCommand(command, output);
    parseNetworks(output, networks, &network_count);
    
    if (network_count == 0) {
        printf("No Wi-Fi networks found.\n");
        return 0;
    }

    displayNetworks(networks, network_count);
    return 0;
}