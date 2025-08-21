//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[50];
    char signal[10];
} WiFiNetwork;

void parseNetworkLine(const char *line, WiFiNetwork *network) {
    char *ssid = strstr(line, "SSID: ");
    char *signal = strstr(line, "Signal: ");

    if (ssid && signal) {
        sscanf(ssid + 6, "%[^;];", network->ssid);
        sscanf(signal + 8, "%[^\n]", network->signal);
    }
}

void displayNetworks(WiFiNetwork networks[], int count) {
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("===========================\n");

    for (int i = 0; i < count; ++i) {
        printf("SSID: %-30s | Signal: %s\n", networks[i].ssid, networks[i].signal);
    }

    printf("===========================\n");
}

int main() {
    FILE *fp;
    char command[] = "nmcli -t -f ssid,SIGNAL dev wifi";
    char buffer[BUFFER_SIZE];
    WiFiNetwork networks[MAX_NETWORKS];
    int count = 0;

    fp = popen(command, "r");

    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        return 1;
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL && count < MAX_NETWORKS) {
        parseNetworkLine(buffer, &networks[count]);
        count++;
    }

    pclose(fp);

    displayNetworks(networks, count);

    return 0;
}