//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <limits.h>

#define MAX_AP 100
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[33];     // SSID of the access point
    int signal_level;  // Signal strength in dBm
} WiFiNetwork;

// Function to read the output of the command
int read_command_output(const char* cmd, char* output, size_t output_size) {
    FILE* pipe = popen(cmd, "r");
    if (!pipe) {
        perror("popen failed");
        return -1;
    }
    fgets(output, output_size, pipe);
    pclose(pipe);
    return 0;
}

// Function to parse the network details from the "iwlist" command output
int parse_wi_fi_networks(WiFiNetwork* networks, int* count) {
    char buffer[BUFFER_SIZE];
    char cmd[] = "sudo iwlist wlan0 scan | grep -E 'SSID|Signal level'";

    if (read_command_output(cmd, buffer, sizeof(buffer)) != 0) {
        return -1;
    }

    char* line = strtok(buffer, "\n");
    *count = 0;
    while (line != NULL && *count < MAX_AP) {
        if (strstr(line, "SSID:")) {
            sscanf(line, " SSID:\"%32[^\"]\"", networks[*count].ssid);
        } 
        else if (strstr(line, "Signal level=")) {
            int signal_level;
            sscanf(line, " Signal level=%d", &signal_level);
            networks[*count].signal_level = signal_level;
            (*count)++;
        }
        line = strtok(NULL, "\n");
    }
    return 0;
}

// Function to display the found Wi-Fi networks
void display_networks(const WiFiNetwork* networks, int count) {
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("%-35s %-15s\n", "SSID", "Signal Strength (dBm)");
    printf("-----------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-35s %-15d\n", networks[i].ssid, networks[i].signal_level);
    }
    printf("-----------------------------------------------------\n");
}

int main() {
    WiFiNetwork networks[MAX_AP];
    int network_count = 0;

    if (parse_wi_fi_networks(networks, &network_count) != 0) {
        fprintf(stderr, "Failed to retrieve Wi-Fi networks.\n");
        return EXIT_FAILURE;
    }

    if (network_count == 0) {
        printf("No Wi-Fi networks found.\n");
    } else {
        display_networks(networks, network_count);
    }

    return EXIT_SUCCESS;
}