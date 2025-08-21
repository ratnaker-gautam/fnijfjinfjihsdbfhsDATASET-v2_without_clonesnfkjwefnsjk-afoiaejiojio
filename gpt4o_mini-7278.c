//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 256

typedef struct {
    char ssid[32];
    int signal_strength; // in dBm
} WiFiNetwork;

int parse_networks(const char *output, WiFiNetwork networks[], int max_networks) {
    const char *ptr = output;
    char ssid_buffer[32];
    int strength;
    int count = 0;

    while (count < max_networks && 
           (ptr = strstr(ptr, "ESSID:"))) {
        ptr += strlen("ESSID:\"");
        int i = 0;
        // Extract SSID
        while (*ptr != '\"' && *ptr != '\0' && i < sizeof(ssid_buffer) - 1) {
            ssid_buffer[i++] = *ptr++;
        }
        ssid_buffer[i] = '\0';

        // Look for the signal strength
        ptr = strstr(ptr, "Signal level=");
        if (ptr) {
            ptr += strlen("Signal level=");
            sscanf(ptr, "%d", &strength);
            strncpy(networks[count].ssid, ssid_buffer, sizeof(networks[count].ssid));
            networks[count].signal_strength = strength;
            count++;
        }
        ptr = strstr(ptr, "\n"); // Move to next line
    }
    return count;
}

void display_networks(WiFiNetwork networks[], int count) {
    printf("%-32s | %s\n", "SSID", "Signal Strength (dBm)");
    printf("---------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-32s | %d\n", networks[i].ssid, networks[i].signal_strength);
    }
}

int main() {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "iwlist wlan0 scan 2>/dev/null");

    // Execute the command and read the output
    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(EXIT_FAILURE);
    }

    char output[BUFFER_SIZE * MAX_NETWORKS];
    char *current = output;
    while (fgets(current, sizeof(output) - (current - output), fp) != NULL) {
        current += strlen(current);
    }
    pclose(fp);

    WiFiNetwork networks[MAX_NETWORKS];
    int network_count = parse_networks(output, networks, MAX_NETWORKS);

    // Display the results
    if (network_count > 0) {
        display_networks(networks, network_count);
    } else {
        printf("No Wi-Fi networks found.\n");
    }

    return 0;
}