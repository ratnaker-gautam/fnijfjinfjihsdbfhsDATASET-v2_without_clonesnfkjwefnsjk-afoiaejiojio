//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define COMMAND_LENGTH 128
#define BUFFER_SIZE 1024

// Structure to hold the details of a wireless network
typedef struct {
    char ssid[32];
    char quality[16];
    char encryption[32];
} WirelessNetwork;

// Function to parse the output of iwlist command
void parseIWListOutput(char *output, WirelessNetwork *networks, int *network_count) {
    char *line_ptr = strtok(output, "\n");
    while (line_ptr != NULL) {
        if (strstr(line_ptr, "ESSID") != NULL) {
            sscanf(line_ptr, "          ESSID:\"%[^\"]\"", networks[*network_count].ssid);
        }
        if (strstr(line_ptr, "Quality") != NULL) {
            sscanf(line_ptr, "          Quality=%[^ ]", networks[*network_count].quality);
        }
        if (strstr(line_ptr, "Encryption") != NULL) {
            sscanf(line_ptr, "          Encryption key:%s", networks[*network_count].encryption);
            strcpy(networks[*network_count].encryption, (strcmp(networks[*network_count].encryption, "on") == 0) ? "Yes" : "No");
            (*network_count)++;
        }
        line_ptr = strtok(NULL, "\n");
    }
}

// Function to execute the iwlist command
void executeIWList(const char *interface, WirelessNetwork *networks, int *network_count) {
    char command[COMMAND_LENGTH];
    snprintf(command, sizeof(command), "iwlist %s scanning", interface);

    // Execute the command and get the output
    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run iwlist command");
        exit(1);
    }

    char output[BUFFER_SIZE] = "";
    
    // Read the output into a buffer
    while (fgets(output, sizeof(output) - 1, fp) != NULL) {
        strcat(output, output);
    }

    pclose(fp);

    // Parse the output to retrieve network information
    parseIWListOutput(output, networks, network_count);
}

// Function to output the scanned networks
void displayNetworks(WirelessNetwork *networks, int network_count) {
    printf("\n--- Wireless Networks Scanned ---\n");
    printf("%-32s %-16s %-10s\n", "SSID", "Quality", "Encryption");
    printf("---------------------------------------------\n");
    for (int i = 0; i < network_count; i++) {
        printf("%-32s %-16s %-10s\n", networks[i].ssid, networks[i].quality, networks[i].encryption);
    }
}

int main() {
    WirelessNetwork networks[50]; // Array to hold wireless networks
    int network_count = 0; // Count of scanned networks

    char *wifi_interface = "wlan0"; // Change to your wireless interface name
    printf("Scanning for wireless networks on interface: %s...\n", wifi_interface);
    
    // Execute the iwlist command to scan for wireless networks
    executeIWList(wifi_interface, networks, &network_count);
    
    // Display the networks found
    displayNetworks(networks, network_count);

    return 0;
}