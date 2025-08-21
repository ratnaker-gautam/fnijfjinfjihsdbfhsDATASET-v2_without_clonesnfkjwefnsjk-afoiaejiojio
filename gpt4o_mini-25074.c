//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_NETWORKS 50

typedef struct {
    char ssid[33];        // SSID Max length is 32 characters + NULL terminator
    int signal_level;     // Signal strength level
} WiFiNetwork;

void executeCommand(const char *command, char *output) {
    FILE *fp;
    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    while (fgets(output, BUFFER_SIZE, fp) != NULL) {}
    
    pclose(fp);
}

void parseOutput(char *output, WiFiNetwork networks[], int *count) {
    char *line;
    line = strtok(output, "\n");
    while (line != NULL && *count < MAX_NETWORKS) {
        if (strstr(line, "ESSID:") != NULL) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[*count].ssid);
        }
        if (strstr(line, "Signal level=") != NULL) {
            sscanf(line, " Signal level=%d", &networks[*count].signal_level);
            (*count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void displayNetworks(WiFiNetwork networks[], int count) {
    printf("\nAvailable Wi-Fi Networks and their Signal Strength:\n");
    printf("----------------------------------------------------\n");
    printf("%-32s | %s\n", "SSID", "Signal Level (dBm)");
    printf("----------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-32s | %d dBm\n", networks[i].ssid, networks[i].signal_level);
    }

    printf("----------------------------------------------------\n");
}

int main() {
    char command[] = "sudo iwlist wlan0 scanning | grep -E 'ESSID|Signal level'";
    char output[BUFFER_SIZE];
    WiFiNetwork networks[MAX_NETWORKS];
    int network_count = 0;

    executeCommand(command, output);
    parseOutput(output, networks, &network_count);
    displayNetworks(networks, network_count);

    return 0;
}