//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_NETWORKS 64

typedef struct {
    char ssid[32];
    int signal_strength;
} Network;

void print_header() {
    printf("\nWi-Fi Signal Strength Analyzer\n");
    printf("===============================\n");
}

void parse_iwconfig_output(char *output, Network *networks, int *count) {
    char *line = strtok(output, "\n");
    while (line != NULL) {
        if (strstr(line, "ESSID")) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[*count].ssid);
        } 
        if (strstr(line, "Signal level")) {
            sscanf(line, " Signal level=%d", &networks[*count].signal_strength);
            (*count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void display_results(Network *networks, int count) {
    printf("\n%-32s | %s\n", "SSID", "Signal Strength (dBm)");
    printf("-------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-32s | %d dBm\n", networks[i].ssid, networks[i].signal_strength);
    }
}

void analyze_wifi_signal() {
    char command[] = "iwconfig 2>/dev/null";
    char output[BUFFER_SIZE];
    FILE *fp;
    
    fp = popen(command, "r");
    
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n" );
        exit(1);
    }

    int count = 0;
    Network networks[MAX_NETWORKS];
    
    if (fread(output, sizeof(char), BUFFER_SIZE, fp) > 0) {
        parse_iwconfig_output(output, networks, &count);
    }
    
    pclose(fp);

    display_results(networks, count);
}

int main() {
    print_header();
    analyze_wifi_signal();
    return 0;
}