//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define LINE_LENGTH 256

typedef struct {
    char ssid[32];
    int signal_strength;
} WiFiNetwork;

void clear_screen() {
    // Clear the terminal screen
    printf("\033[H\033[J");
}

void display_networks(WiFiNetwork networks[], int count) {
    printf("Detected Wi-Fi Networks:\n");
    printf("------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("SSID: %-30s Signal Strength: %d dBm\n", networks[i].ssid, networks[i].signal_strength);
    }
    printf("------------------------------------\n");
}

int parse_iw_output(char *output, WiFiNetwork networks[]) {
    char *line = strtok(output, "\n");
    int count = 0;

    while (line && count < MAX_NETWORKS) {
        char *ssid = strstr(line, "SSID:");
        char *signal = strstr(line, "signal: ");

        if (ssid && signal) {
            sscanf(ssid, "SSID: %s", networks[count].ssid);
            sscanf(signal, "signal: %d", &networks[count].signal_strength);
            count++;
        }

        line = strtok(NULL, "\n");
    }
    return count;
}

int get_wifi_networks(WiFiNetwork networks[]) {
    FILE *fp;
    char path[LINE_LENGTH];
    char output[LINE_LENGTH * MAX_NETWORKS];
    int network_count = 0;

    // Use the 'iw' command to get the Wi-Fi networks
    fp = popen("iw dev wlan0 scan | grep -e 'SSID' -e 'signal:'", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run iw command\n");
        return -1;
    }

    // Read the output data
    while (fgets(path, sizeof(path), fp) != NULL) {
        strcat(output, path);
    }
    pclose(fp);

    network_count = parse_iw_output(output, networks);
    return network_count;
}

int main() {
    WiFiNetwork networks[MAX_NETWORKS] = {0};
    int network_count;

    while (1) {
        clear_screen();
        network_count = get_wifi_networks(networks);

        if (network_count < 0) {
            fprintf(stderr, "Error retrieving Wi-Fi networks. Please ensure you have the necessary permissions.\n");
            return EXIT_FAILURE;
        }

        display_networks(networks, network_count);
        printf("Press Ctrl+C to refresh or exit\n");
        sleep(5);
    }

    return EXIT_SUCCESS;
}