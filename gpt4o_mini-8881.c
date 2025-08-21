//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_SSID_LENGTH 32

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength;
    char security[20];
} WiFiNode;

void parse_iw_output(const char *command, WiFiNode *nodes, int *node_count) {
    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(EXIT_FAILURE);
    }

    char line[256];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Assuming output format is similar to:
        // BSSID: <xx:xx:xx:xx:xx:xx>, SSID: <SSID>, Signal: <dBm>, Security: <WPA2>
        char bssid[18];
        char ssid[MAX_SSID_LENGTH];
        int signal_strength;
        char security[20];

        if (sscanf(line, "%*s %*[^,], SSID: %[^,], Signal: %d, Security: %s", ssid, &signal_strength, security) == 3) {
            strncpy(nodes[*node_count].ssid, ssid, MAX_SSID_LENGTH);
            nodes[*node_count].signal_strength = signal_strength;
            strncpy(nodes[*node_count].security, security, sizeof(nodes[*node_count].security));
            (*node_count)++;
        }
    }

    pclose(fp);
}

void print_wifi_nodes(WiFiNode *nodes, int node_count) {
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("%-32s %-16s %-20s\n", "SSID", "Signal Strength (dBm)", "Security");
    printf("----------------------------------------------------------\n");

    for (int i = 0; i < node_count; i++) {
        printf("%-32s %-16d %-20s\n", nodes[i].ssid, nodes[i].signal_strength, nodes[i].security);
    }
}

int main() {
    WiFiNode nodes[MAX_NODES];
    int node_count = 0;

    // Command to scan Wi-Fi networks (should be run with appropriate permissions)
    const char *command = "iw dev wlan0 scan | grep -e 'SSID:' -e 'signal:' -e 'WPA'"; // Adjust interface name if needed

    parse_iw_output(command, nodes, &node_count);
    print_wifi_nodes(nodes, node_count);

    return 0;
}