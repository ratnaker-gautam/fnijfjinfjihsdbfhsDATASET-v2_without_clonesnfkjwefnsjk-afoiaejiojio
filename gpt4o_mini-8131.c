//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NETWORKS 100
#define SSID_LENGTH 32
#define BUFFER_SIZE 256

typedef struct {
    char ssid[SSID_LENGTH];
    int signal_strength; // in dBm
} WiFiNetwork;

void clear_buffer(char *buffer, size_t size) {
    memset(buffer, 0, size);
}

void parse_iwlist_output(char *output, WiFiNetwork networks[], int *network_count) {
    char *line = strtok(output, "\n");
    while (line != NULL && *network_count < MAX_NETWORKS) {
        if (strstr(line, "ESSID:") != NULL) {
            char *ssid_start = strstr(line, "\"") + 1;  // Skip initial quote
            char *ssid_end = strstr(ssid_start, "\"");
            *ssid_end = '\0';  // Null-terminate the string
            strncpy(networks[*network_count].ssid, ssid_start, SSID_LENGTH - 1);
        }
        if (strstr(line, "Signal level=") != NULL) {
            sscanf(line, " Signal level=%d", &networks[*network_count].signal_strength);
            (*network_count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void display_networks(WiFiNetwork networks[], int network_count) {
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("%-30s %-15s\n", "SSID", "Signal Strength (dBm)");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < network_count; i++) {
        printf("%-30s %-15d\n", networks[i].ssid, networks[i].signal_strength);
    }
}

int main() {
    char buffer[BUFFER_SIZE];
    WiFiNetwork networks[MAX_NETWORKS];
    int network_count = 0;

    // Clear the buffer
    clear_buffer(buffer, sizeof(buffer));
    
    // Execute command to scan for Wi-Fi networks
    FILE *fp = popen("sudo iwlist scan | grep -E 'ESSID:|Signal level='", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return 1;
    }

    // Read the output
    size_t read_size;
    char output[BUFFER_SIZE * 10] = "";
    while ((read_size = fread(buffer, sizeof(char), sizeof(buffer) - 1, fp)) > 0) {
        buffer[read_size] = '\0'; // Ensure null-termination
        strncat(output, buffer, sizeof(output) - strlen(output) - 1);
        clear_buffer(buffer, sizeof(buffer));
    }

    // Close the process
    pclose(fp);

    // Parse the received output
    parse_iwlist_output(output, networks, &network_count);

    // Display the Wi-Fi networks
    display_networks(networks, network_count);

    return 0;
}