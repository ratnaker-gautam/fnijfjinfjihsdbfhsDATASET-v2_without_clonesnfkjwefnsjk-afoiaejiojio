//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <errno.h>

#define MAX_NODES 100
#define COMMAND "nmcli -t -f ssid,signal dev wifi"
#define BUFFER_SIZE 256

typedef struct {
    char ssid[BUFFER_SIZE];
    int signal_strength;
} WifiNetwork;

void parse_wifi_data(char *data, WifiNetwork *networks, int *count) {
    char *line = strtok(data, "\n");
    while (line != NULL) {
        if (*count < MAX_NODES) {
            sscanf(line, "%[^:]:%d", networks[*count].ssid, &networks[*count].signal_strength);
            (*count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void print_networks(WifiNetwork *networks, int count) {
    printf("Available Wi-Fi Networks:\n");
    printf("---------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("SSID: %-30s Signal Strength: %d dBm\n", networks[i].ssid, networks[i].signal_strength);
    }
    printf("---------------------------------\n");
}

int main() {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    char wifi_data[BUFFER_SIZE * MAX_NODES];
    WifiNetwork networks[MAX_NODES];
    int count = 0;

    // Clear the wifi_data buffer
    memset(wifi_data, 0, sizeof(wifi_data));
    
    // Execute nmcli to get Wi-Fi data
    fp = popen(COMMAND, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command: %s\n", strerror(errno));
        return 1;
    }

    // Read the output a line at a time - output it.
    while (fgets(buffer, sizeof(buffer) - 1, fp) != NULL) {
        strncat(wifi_data, buffer, sizeof(wifi_data) - strlen(wifi_data) - 1);
    }

    // Close the command stream
    pclose(fp);

    // Parse the Wi-Fi data
    parse_wifi_data(wifi_data, networks, &count);

    // Print the networks
    print_networks(networks, count);

    return 0;
}