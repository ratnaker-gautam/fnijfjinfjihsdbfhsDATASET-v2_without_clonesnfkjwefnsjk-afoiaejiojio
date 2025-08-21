//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256
#define COMMAND "iwlist scan"

typedef struct {
    char ssid[32];
    int signal_strength;
} WiFiNetwork;

void execute_command(const char *command, char *output) {
    FILE *fp;
    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(EXIT_FAILURE);
    }
    fgets(output, BUFFER_SIZE, fp);
    pclose(fp);
}

void parse_output(const char *output, WiFiNetwork *networks, int *count) {
    char *ptr = strstr(output, "Cell");
    while (ptr != NULL && *count < 10) {
        ptr = strstr(ptr, "ESSID:\"");
        if (ptr) {
            sscanf(ptr, "ESSID:\"%[^\"]\"", networks[*count].ssid);
            ptr = strstr(ptr, "Signal level=");
            if (ptr) {
                sscanf(ptr, "Signal level=%d", &networks[*count].signal_strength);
                (*count)++;
            }
        }
        ptr++;
    }
}

void display_networks(WiFiNetwork *networks, int count) {
    printf("\n--- Wi-Fi Signal Strength Analyzer ---\n");
    printf("%-32s  %s\n", "SSID", "Signal Strength (dBm)");
    printf("--------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-32s  %d\n", networks[i].ssid, networks[i].signal_strength);
    }
    
    printf("--------------------------------------\n");
}

void sort_networks(WiFiNetwork *networks, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (networks[j].signal_strength < networks[j + 1].signal_strength) {
                WiFiNetwork temp = networks[j];
                networks[j] = networks[j + 1];
                networks[j + 1] = temp;
            }
        }
    }
}

int main() {
    char command_output[BUFFER_SIZE * 10] = {0};
    WiFiNetwork networks[10];
    int network_count = 0;

    execute_command(COMMAND, command_output);
    parse_output(command_output, networks, &network_count);
    sort_networks(networks, network_count);
    display_networks(networks, network_count);

    return 0;
}