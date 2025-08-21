//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define MAX_NETWORKS 100

typedef struct {
    char ssid[34];
    char mac[18];
    int signal_strength;
    int frequency;
} WirelessNetwork;

void trim_newline(char *str) {
    char *pos;
    if ((pos = strchr(str, '\n')) != NULL) {
        *pos = '\0';
    }
}

void parse_iwlist_output(char *output, WirelessNetwork *networks, int *count) {
    char *line = strtok(output, "\n");
    int index = 0;

    while (line != NULL && index < MAX_NETWORKS) {
        if (strstr(line, "ESSID:") != NULL) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[index].ssid);
        }
        if (strstr(line, "Address:") != NULL) {
            sscanf(line, " Address: %s", networks[index].mac);
        }
        if (strstr(line, "Signal level=") != NULL) {
            sscanf(line, " Signal level=%d", &networks[index].signal_strength);
        }
        if (strstr(line, "Frequency:") != NULL) {
            sscanf(line, " Frequency:%d", &networks[index].frequency);
        }
        if (strlen(networks[index].ssid) > 0 && strlen(networks[index].mac) > 0) {
            index++;
            memset(&networks[index], 0, sizeof(WirelessNetwork)); // reset for next network
        }
        line = strtok(NULL, "\n");
    }
    *count = index;
}

void display_networks(WirelessNetwork *networks, int count) {
    printf("\n%-34s %-18s %-17s %-12s\n", "SSID", "MAC Address", "Signal Strength", "Frequency");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-34s %-18s %-17d dBm   %d MHz\n",
               networks[i].ssid,
               networks[i].mac,
               networks[i].signal_strength,
               networks[i].frequency);
    }
}

int main() {
    char buffer[BUFFER_SIZE];
    WirelessNetwork networks[MAX_NETWORKS];
    int network_count = 0;

    // Run the iwlist command to scan wireless networks
    FILE *fp = popen("sudo iwlist scan", "r");
    if (fp == NULL) {
        perror("Failed to run iwlist command");
        return 1;
    }

    // Read the command output
    fread(buffer, sizeof(char), BUFFER_SIZE, fp);
    pclose(fp);

    // Parse the output of iwlist
    parse_iwlist_output(buffer, networks, &network_count);
    
    // Display the results
    display_networks(networks, network_count);

    return 0;
}