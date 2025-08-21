//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>

#define BUFFER_SIZE 2048
#define MAX_WIFI_NETWORKS 100

typedef struct {
    char ssid[32];
    int signal_strength;
} WifiNetwork;

void parse_wifi_output(char *output, WifiNetwork *networks, int *count) {
    char *line = strtok(output, "\n");
    while (line != NULL && *count < MAX_WIFI_NETWORKS) {
        if (strstr(line, "SSID:") != NULL) {
            sscanf(line, "SSID: %s", networks[*count].ssid);
        } else if (strstr(line, "Signal:") != NULL) {
            sscanf(line, "Signal: %d", &networks[*count].signal_strength);
            (*count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void sort_wifi_networks(WifiNetwork *networks, int count) {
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

void display_wifi_networks(WifiNetwork *networks, int count) {
    printf("\nDetected Wi-Fi Networks:\n");
    printf("%-30s %-15s\n", "SSID", "Signal Strength(dBm)");
    printf("------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-30s %-15d\n", networks[i].ssid, networks[i].signal_strength);
    }
    printf("------------------------------------\n");
}

void get_wifi_signal_strength() {
    char buffer[BUFFER_SIZE];
    WifiNetwork networks[MAX_WIFI_NETWORKS];
    int network_count = 0;

    // Command to get Wi-Fi signal strength information
    FILE *fp = popen("nmcli -f SSID,SIGNAL device wifi", "r");
    if (fp == NULL) {
        perror("popen failed");
        exit(EXIT_FAILURE);
    }

    // Reading the output of the command
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        parse_wifi_output(buffer, networks, &network_count);
    }

    // Cleaning up
    pclose(fp);
    
    // Sorting the networks based on signal strength
    sort_wifi_networks(networks, network_count);

    // Displaying the sorted networks
    display_wifi_networks(networks, network_count);
}

int main() {
    printf("Wi-Fi Signal Strength Analyzer\n");
    printf("------------------------------------\n");
    
    get_wifi_signal_strength();

    return 0;
}