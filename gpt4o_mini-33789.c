//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define COMMAND "iwlist wlan0 scan"

typedef struct {
    char ssid[32];
    char quality[8];
    char signal_level[16];
} Network;

void print_networks(Network networks[], int count) {
    printf("\n😊  Happy Wireless Network Scanner  😊\n");
    printf("╔════════════════════════════════════╗\n");
    printf("║              Networks              ║\n");
    printf("╠══════════════╦══════════╦════════╣\n");
    printf("║      SSID    ║  Quality  ║  Signal ║\n");
    printf("╠══════════════╬══════════╬════════╣\n");
    
    for (int i = 0; i < count; i++) {
        printf("║  %-12s ║  %-7s ║  %-6s  ║\n", networks[i].ssid, networks[i].quality, networks[i].signal_level);
    }
    
    printf("╚══════════════╩══════════╩════════╝\n");
}

void parse_output(char *output, Network networks[], int *network_count) {
    char *line = strtok(output, "\n");
    while (line != NULL) {
        if (strstr(line, "ESSID:") != NULL) {
            strncpy(networks[*network_count].ssid, line + 7, 32);
            networks[*network_count].ssid[strcspn(networks[*network_count].ssid, "\"")] = '\0';
        } else if (strstr(line, "Quality=") != NULL) {
            sscanf(line, " Quality=%s", networks[*network_count].quality);
        } else if (strstr(line, "Signal level=") != NULL) {
            sscanf(line, " Signal level=%s", networks[*network_count].signal_level);
            (*network_count)++;
        }
        line = strtok(NULL, "\n");
    }
}

int main() {
    char buffer[4096];
    Network networks[MAX_NETWORKS];
    int network_count = 0;

    printf("🎉 Welcome to the Happy Wireless Network Scanner! 🎉\n");
    printf("🕵️‍♂️ Scanning for available networks...\n");
    
    FILE *fp = popen(COMMAND, "r");
    if (fp == NULL) {
        fprintf(stderr, "🚨 Failed to run command\n");
        return 1;
    }

    printf("🔍 Gathering wireless network information...\n");

    size_t bytes_read = fread(buffer, sizeof(char), sizeof(buffer) - 1, fp);
    buffer[bytes_read] = '\0'; // Null-terminate the buffer
    pclose(fp);

    // Parsing the output from iwlist
    parse_output(buffer, networks, &network_count);

    // Print the discovered networks
    print_networks(networks, network_count);

    printf("🎊 Happy Scanning Complete! 🎊\n");
    return 0;
}