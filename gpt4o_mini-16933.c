//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 256

typedef struct {
    char ssid[BUFFER_SIZE];
    char signal_strength[BUFFER_SIZE];
    char encryption[BUFFER_SIZE];
} Network;

// Function to execute the command and read the output
void execute_command(const char *cmd, char *output, size_t output_size) {
    FILE *fp;
    fp = popen(cmd, "r");
    if (fp == NULL) {
        perror("popen failed");
        exit(EXIT_FAILURE);
    }

    fgets(output, output_size, fp);
    pclose(fp);
}

// Function to scan for wireless networks
int scan_networks(Network networks[]) {
    char buffer[BUFFER_SIZE];
    char *ssid_start, *ss;
    int network_count = 0;

    // Command to execute
    const char *command = "iwlist wlan0 scan | grep -E 'ESSID|Signal|Encryption'";
    
    execute_command(command, buffer, sizeof(buffer));

    // Parse the output
    char *line = strtok(buffer, "\n");
    while (line != NULL) {
        if (strstr(line, "ESSID:") != NULL) {
            ssid_start = strstr(line, ":") + 2; // get string after 'ESSID: '
            strcpy(networks[network_count].ssid, ssid_start);
            network_count++;
        }
        if (strstr(line, "Signal level=") != NULL) {
            ss = strstr(line, "level=") + 6; // get string after 'level='
            snprintf(networks[network_count - 1].signal_strength, BUFFER_SIZE, "%s", ss);
        }
        if (strstr(line, "Encryption key:") != NULL) {
            if (strstr(line, "on") != NULL) {
                strcpy(networks[network_count - 1].encryption, "Enabled");
            } else {
                strcpy(networks[network_count - 1].encryption, "Disabled");
            }
        }
        line = strtok(NULL, "\n");
    }

    return network_count;
}

// Function to display scanned networks
void display_networks(Network networks[], int count) {
    printf("Scanned Wi-Fi Networks:\n");
    printf("%-30s %-20s %-20s\n", "SSID", "Signal Strength", "Encryption");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-30s %-20s %-20s\n", networks[i].ssid, networks[i].signal_strength, networks[i].encryption);
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int network_count;

    printf("Starting Wi-Fi Scanner...\n");
    network_count = scan_networks(networks);
    display_networks(networks, network_count);

    return 0;
}