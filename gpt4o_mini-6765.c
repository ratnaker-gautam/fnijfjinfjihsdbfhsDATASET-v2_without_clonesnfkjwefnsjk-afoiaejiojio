//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUF 1024
#define MAX_NETWORKS 100

typedef struct {
    char ssid[32];       // SSID of the network
    char mac[18];        // MAC address of the network
    char signal[8];      // Signal strength
} Network;

void parse_output(char *output, Network *networks, int *count) {
    char *line = strtok(output, "\n");
    while (line) {
        if (strstr(line, "ESSID")) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[*count].ssid);
        }
        if (strstr(line, "Address:")) {
            sscanf(line, " Address: %s", networks[*count].mac);
        }
        if (strstr(line, "Signal level=")) {
            sscanf(line, " Signal level=%s", networks[*count].signal);
            (*count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void display_networks(Network *networks, int count) {
    printf("\n%-20s %-20s %-10s\n", "SSID", "MAC Address", "Signal");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-20s %-20s %-10s\n", networks[i].ssid, networks[i].mac, networks[i].signal);
    }
}

int main() {
    FILE *fp;
    char output[MAX_BUF];
    Network networks[MAX_NETWORKS];
    int count = 0;

    // Execute the iwlist command to scan for networks
    fp = popen("iwlist scan 2>/dev/null", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error executing iwlist command\n");
        return EXIT_FAILURE;
    }

    // Read the output of the command
    char output_buffer[MAX_BUF];
    while (fgets(output_buffer, sizeof(output_buffer), fp) != NULL) {
        strcat(output, output_buffer);
    }

    // Close the file pointer
    pclose(fp);

    // Parse the output and store in networks array
    parse_output(output, networks, &count);

    // Display the found networks
    display_networks(networks, count);
    
    return EXIT_SUCCESS;
}