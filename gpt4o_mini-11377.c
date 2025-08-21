//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 512

typedef struct {
    char ssid[30];
    int signal_strength;
    char encryption[10];
} Network;

void parse_output(const char *output, Network networks[], int *network_count) {
    char *line;
    char copy_output[BUFFER_SIZE];
    strncpy(copy_output, output, sizeof(copy_output));

    line = strtok(copy_output, "\n");
    
    while (line != NULL) {
        if (strstr(line, "ESSID") != NULL) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[*network_count].ssid);
        }
        if (strstr(line, "Signal level") != NULL) {
            sscanf(line, " Signal level=%d", &networks[*network_count].signal_strength);
        }
        if (strstr(line, "Encryption key") != NULL) {
            if (strstr(line, "on")) {
                strcpy(networks[*network_count].encryption, "Protected");
            } else {
                strcpy(networks[*network_count].encryption, "Open");
            }
        }
        if (strlen(networks[*network_count].ssid) > 0 &&
            networks[*network_count].signal_strength != 0) {
            (*network_count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void scan_networks(Network networks[], int *network_count) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    char command[100];

    strcpy(command, "sudo iwlist wlan0 scan 2>/dev/null");
    
    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    char output[BUFFER_SIZE] = {0};
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        strcat(output, buffer);
    }

    pclose(fp);
    parse_output(output, networks, network_count);
}

void print_networks(Network networks[], int network_count) {
    printf("%-30s %-20s %-10s\n", "SSID", "Signal Strength", "Encryption");
    printf("-----------------------------------------------------------\n");

    for (int i = 0; i < network_count; i++) {
        printf("%-30s %-20d %-10s\n", networks[i].ssid, networks[i].signal_strength, networks[i].encryption);
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int network_count = 0;

    scan_networks(networks, &network_count);
    
    print_networks(networks, network_count);

    return 0;
}