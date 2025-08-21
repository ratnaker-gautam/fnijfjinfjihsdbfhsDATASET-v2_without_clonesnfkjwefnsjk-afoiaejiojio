//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 50
#define SSID_LENGTH 32
#define SIGNAL_LENGTH 10

typedef struct {
    char ssid[SSID_LENGTH];
    char signal[SIGNAL_LENGTH];
} WifiNetwork;

void clearBuffer(char *buffer, size_t size) {
    for (size_t i = 0; i < size; i++) {
        buffer[i] = '\0';
    }
}

void parseNetworkData(char *line, WifiNetwork *network) {
    char *ssidStart = strstr(line, "ESSID:");
    char *signalStart = strstr(line, "Signal level=");

    if (ssidStart && signalStart) {
        strncpy(network->ssid, ssidStart + 7, SSID_LENGTH - 1);
        network->ssid[SSID_LENGTH - 1] = '\0'; // Ensure null-termination

        strncpy(network->signal, signalStart + 13, SIGNAL_LENGTH - 1);
        char *endSignal = strchr(network->signal, 'd');
        if (endSignal) {
            *endSignal = '\0'; // Cut off at 'dBm'
        }
    }
}

void displayNetworks(WifiNetwork networks[], int count) {
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("==========================\n");
    printf("%-32s %s\n", "SSID", "Signal Strength (dBm)");
    printf("==========================\n");

    for (int i = 0; i < count; i++) {
        printf("%-32s %s\n", networks[i].ssid, networks[i].signal);
    }
    printf("==========================\n");
}

int main() {
    FILE *fp;
    char command[] = "sudo iwlist scan 2>/dev/null";
    char line[1024];
    WifiNetwork networks[MAX_NETWORKS];
    int networkCount = 0;

    // Execute command and read output
    if ((fp = popen(command, "r")) == NULL) {
        fprintf(stderr, "Failed to run command\n");
        return 1;
    }

    // Read output line by line
    while (fgets(line, sizeof(line) - 1, fp) != NULL) {
        if (strstr(line, "ESSID:") && networkCount < MAX_NETWORKS) {
            parseNetworkData(line, &networks[networkCount]);
            networkCount++;
        }
    }

    // Close the command stream
    pclose(fp);

    // Display the results
    displayNetworks(networks, networkCount);

    return 0;
}