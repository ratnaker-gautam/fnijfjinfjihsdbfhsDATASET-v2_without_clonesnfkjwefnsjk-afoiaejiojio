//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[33]; // WLAN SSID, max length 32 characters + 1 for null terminator
    char signal_level[16]; // Signal level description, e.g., "-50 dBm"
    char encryption[16]; // Encryption type
} WirelessNetwork;

void trim_whitespace(char* str) {
    char* end;
    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return;
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    *(end + 1) = '\0';
}

int parse_network_info(WirelessNetwork* networks, const char* buffer, int* count) {
    char* line = strtok((char*)buffer, "\n");
    int current_count = 0;

    while (line != NULL && current_count < MAX_NETWORKS) {
        WirelessNetwork network;
        // Example parsing logic: Modify to suit 'iwlist' output structure
        sscanf(line, " Cell %*d - Address: %*s\n SSID: %32[^\n]  \n Signal level=%15s  \n Encryption key:%15s",
               network.ssid, network.signal_level, network.encryption);

        trim_whitespace(network.ssid);
        trim_whitespace(network.signal_level);
        trim_whitespace(network.encryption);

        networks[current_count++] = network;
        line = strtok(NULL, "\n");
    }

    *count = current_count;
    return 0;
}

void print_networks(WirelessNetwork* networks, int count) {
    printf("\nAvailable Wireless Networks:\n");
    printf("%-35s %-20s %-15s\n", "SSID", "Signal Level", "Encryption");
    printf("-------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-35s %-20s %-15s\n", networks[i].ssid, networks[i].signal_level, networks[i].encryption);
    }
}

int scan_wireless_networks() {
    char buffer[BUFFER_SIZE];
    FILE* fp;
    WirelessNetwork networks[MAX_NETWORKS];
    int count = 0;

    // Run 'iwlist wlan0 scan' and capture output
    fp = popen("iwlist wlan0 scan", "r");
    if (fp == NULL) {
        perror("Failed to run iwlist command");
        return -1;
    }

    // Read the output a line at a time - output it.
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // We'll accumulate all lines and parse later
        if (count < BUFFER_SIZE) {
            strcat(buffer, "\n");
        }
    }

    pclose(fp);
    
    // Parse the captured buffer and fill the networks array
    parse_network_info(networks, buffer, &count);
    print_networks(networks, count);

    return 0;
}

int main() {
    printf("Wireless Network Scanner\n");
    printf("========================\n");

    if (scan_wireless_networks() != 0) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}