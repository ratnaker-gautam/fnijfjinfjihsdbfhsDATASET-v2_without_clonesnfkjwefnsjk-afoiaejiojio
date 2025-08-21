//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_OUTPUT_SIZE 2048
#define MAX_NETWORKS 100

typedef struct {
    char ssid[32];
    char mac_address[18];
    int signal_level;
} Network;

void clear_networks(Network *networks, int count) {
    for (int i = 0; i < count; i++) {
        memset(networks[i].ssid, 0, sizeof(networks[i].ssid));
        memset(networks[i].mac_address, 0, sizeof(networks[i].mac_address));
        networks[i].signal_level = 0;
    }
}

void parse_output(const char *output, Network *networks, int *network_count) {
    const char *separator = "Cell";
    const char *current_position = output;

    *network_count = 0;

    while ((current_position = strstr(current_position, separator)) != NULL) {
        if (*network_count >= MAX_NETWORKS) {
            break; // Avoid buffer overflow
        }

        current_position += strlen(separator); // Move past "Cell"  
        sscanf(current_position, " %17s", networks[*network_count].mac_address);

        current_position = strstr(current_position, "ESSID:\"");
        if (current_position) {
            current_position += strlen("ESSID:\"");
            sscanf(current_position, "%31[^\"]", networks[*network_count].ssid);
        }

        current_position = strstr(current_position, "Signal level=");
        if (current_position) {
            current_position += strlen("Signal level=");
            sscanf(current_position, "%d", &networks[*network_count].signal_level);
        }

        (*network_count)++;
        current_position += 1; // Move past the processed part
    }
}

void display_networks(Network *networks, int count) {
    printf("%-20s %-17s %-12s\n", "SSID", "MAC Address", "Signal Level");
    printf("-------------------- ----------------- ------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-20s %-17s %-12d dBm\n", networks[i].ssid, networks[i].mac_address, networks[i].signal_level);
    }
}

int main() {
    char command[] = "sudo iwlist scan";
    char output[MAX_OUTPUT_SIZE];
    FILE *fp;
    Network networks[MAX_NETWORKS];
    int network_count = 0;

    // Clear networks structure
    clear_networks(networks, MAX_NETWORKS);

    // Run command to get scan results
    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    // Read the output a line at a time - output it.
    size_t idx = 0;
    while (fgets(output + idx, sizeof(output) - idx, fp)) {
        idx += strlen(output + idx);
        if (idx >= MAX_OUTPUT_SIZE - 1) {
            break; // Prevent buffer overflow
        }
    }
    pclose(fp);

    // Parse the output to fill the networks array
    parse_output(output, networks, &network_count);

    // Display the networks
    display_networks(networks, network_count);

    return 0;
}