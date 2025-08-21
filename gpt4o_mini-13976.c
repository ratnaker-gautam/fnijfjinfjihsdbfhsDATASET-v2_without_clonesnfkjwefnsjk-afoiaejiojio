//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define COMMAND_BUFFER 256
#define NETWORK_INFO_BUFFER 512

typedef struct {
    char ssid[32];
    char mac[18];
    int signal_strength;
    char encryption[32];
} Network;

void clear_networks(Network* networks, int max_networks) {
    for (int i = 0; i < max_networks; i++) {
        memset(networks[i].ssid, 0, sizeof(networks[i].ssid));
        memset(networks[i].mac, 0, sizeof(networks[i].mac));
        networks[i].signal_strength = 0;
        memset(networks[i].encryption, 0, sizeof(networks[i].encryption));
    }
}

int scan_networks(Network* networks, int max_networks) {
    FILE *fp;
    char command[COMMAND_BUFFER];
    char buffer[NETWORK_INFO_BUFFER];
    int network_count = 0;

    // Command to scan wireless networks
    snprintf(command, sizeof(command), "iwlist wlan0 scan | grep -E 'ESSID:|Address:|Signal level:|Encryption'");

    if ((fp = popen(command, "r")) == NULL) {
        fprintf(stderr, "Failed to run command\n");
        return -1;
    }

    // Scan and process the output
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        char* essid_ptr = strstr(buffer, "ESSID:");
        char* address_ptr = strstr(buffer, "Address:");
        char* signal_ptr = strstr(buffer, "Signal level:");
        char* encryption_ptr = strstr(buffer, "Encryption:");

        if (essid_ptr) {
            if (network_count >= max_networks) break;
            sscanf(essid_ptr, " ESSID:\"%[^\"]\"", networks[network_count].ssid);
        }
        if (address_ptr) {
            sscanf(address_ptr, " Address: %s", networks[network_count].mac);
        }
        if (signal_ptr) {
            sscanf(signal_ptr, " Signal level=%d", &networks[network_count].signal_strength);
        }
        if (encryption_ptr) {
            sscanf(encryption_ptr, " Encryption key:%s", networks[network_count].encryption);
            network_count++;
        }
    }

    pclose(fp);
    return network_count;
}

void print_networks(Network* networks, int count) {
    printf("\nFound %d networks:\n", count);
    printf("%-32s %-18s %-15s %s\n", "SSID", "MAC Address", "Signal Strength", "Encryption");
    printf("---------------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-32s %-18s %-15d %s\n", networks[i].ssid, networks[i].mac, networks[i].signal_strength, networks[i].encryption);
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    clear_networks(networks, MAX_NETWORKS);

    int network_count = scan_networks(networks, MAX_NETWORKS);

    if (network_count < 0) {
        fprintf(stderr, "Error scanning networks\n");
        return EXIT_FAILURE;
    }

    print_networks(networks, network_count);
    return EXIT_SUCCESS;
}