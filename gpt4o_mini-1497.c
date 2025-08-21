//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define SSID_LEN 32
#define CMD_LEN 256

struct Network {
    char ssid[SSID_LEN];
    int signal_strength;
};

void get_wifi_signal_strength(struct Network networks[], int *network_count) {
    FILE *fp;
    char buffer[CMD_LEN];
    int count = 0;

    // Command to scan Wi-Fi networks and extract necessary information
    const char *command = "sudo iwlist wlan0 scan | grep -E 'ESSID|Signal'";
    
    if ((fp = popen(command, "r")) == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strncmp(buffer, "ESSID:", 6) == 0) {
            char *ssid = strchr(buffer, '\"') + 1; // Move to first quote
            char *end_quote = strchr(ssid, '\"');
            if (end_quote) {
                *end_quote = '\0'; // Null-terminate the SSID
            }
            strncpy(networks[count].ssid, ssid, SSID_LEN);
            networks[count].signal_strength = 0; // Initialize signal strength
        }

        if (strncmp(buffer, "Signal level=", 13) == 0) {
            int signal_strength;
            sscanf(buffer, " Signal level=%d", &signal_strength);
            networks[count].signal_strength = signal_strength;
            count++;
        }
    }
    pclose(fp);

    *network_count = count;
}

void display_networks(struct Network networks[], int network_count) {
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("%-32s | Signal Strength (dBm)\n", "SSID");
    printf("------------------------------------------\n");
    
    for (int i = 0; i < network_count; i++) {
        printf("%-32s | %d\n", networks[i].ssid, networks[i].signal_strength);
    }
}

int main(void) {
    struct Network networks[MAX_NETWORKS];
    int network_count = 0;

    get_wifi_signal_strength(networks, &network_count);
    display_networks(networks, network_count);

    return 0;
}