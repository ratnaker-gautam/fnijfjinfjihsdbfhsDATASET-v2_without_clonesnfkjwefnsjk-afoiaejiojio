//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define COMMAND_BUFFER_SIZE 128
#define SSID_BUFFER_SIZE 32

typedef struct {
    char ssid[SSID_BUFFER_SIZE];
    char signal_level[8];
} WifiNetwork;

void executeCommand(const char *command, char *outputBuffer, size_t bufferSize) {
    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(EXIT_FAILURE);
    }

    size_t index = 0;
    while (fgets(outputBuffer + index, bufferSize - index, fp) != NULL) {
        index += strlen(outputBuffer + index);
        if (index >= bufferSize) break;
    }

    pclose(fp);
}

void parseNetworks(const char *output, WifiNetwork networks[], int *networkCount) {
    char *line = strtok((char *)output, "\n");
    *networkCount = 0;

    while (line != NULL && *networkCount < MAX_NETWORKS) {
        if (strstr(line, "ESSID")) {
            sscanf(line, " ESSID: \"%[^\"]\"", networks[*networkCount].ssid);
        }

        if (strstr(line, "Signal level")) {
            sscanf(line, " Signal level=%s", networks[*networkCount].signal_level);
            (*networkCount)++;
        }
        line = strtok(NULL, "\n");
    }
}

void displayNetworks(WifiNetwork networks[], int networkCount) {
    printf("Available Wi-Fi Networks:\n");
    printf("-----------------------------------\n");
    for (int i = 0; i < networkCount; i++) {
        printf("SSID: %s | Signal Level: %s\n", networks[i].ssid, networks[i].signal_level);
    }
    printf("-----------------------------------\n");
}

int main() {
    WifiNetwork networks[MAX_NETWORKS];
    char command[COMMAND_BUFFER_SIZE] = "iwlist wlan0 scan";
    char commandOutput[4096];

    executeCommand(command, commandOutput, sizeof(commandOutput));
    int networkCount;
    parseNetworks(commandOutput, networks, &networkCount);
    displayNetworks(networks, networkCount);

    return 0;
}