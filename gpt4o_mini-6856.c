//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_OUTPUT_SIZE 2048
#define MAX_NETWORKS 50

typedef struct {
    char ssid[32];
    char signal_strength[16];
} Network;

void trim_whitespace(char *str) {
    char *end;
    while(*str == ' ') str++;
    if(*str == 0) return;
    end = str + strlen(str) - 1;
    while(end > str && (*end == ' ' || *end == '\n')) end--;
    end[1] = '\0';
}

int parse_networks(char *output, Network networks[]) {
    int count = 0;
    char *line = strtok(output, "\n");
    while(line != NULL) {
        if (strstr(line, "ESSID:") != NULL) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[count].ssid);
            count++;
        }
        if (strstr(line, "Quality=") != NULL) {
            sscanf(line, " Quality=%s", networks[count - 1].signal_strength);
        }
        line = strtok(NULL, "\n");
    }
    return count;
}

void execute_command(const char *command, char *output) {
    FILE *fp;
    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(EXIT_FAILURE);
    }
    fgets(output, MAX_OUTPUT_SIZE, fp);
    pclose(fp);
}

int main() {
    char command[128];
    char output[MAX_OUTPUT_SIZE];
    Network networks[MAX_NETWORKS];
    
    // Update this according to your wireless interface name
    const char *interface = "wlan0";
    
    snprintf(command, sizeof(command), "iwlist %s scan", interface);
    execute_command(command, output);
    
    int network_count = parse_networks(output, networks);
    
    printf("Available Wireless Networks:\n");
    printf("%-32s | %-16s\n", "SSID", "Signal Strength");
    printf("---------------------------------------------\n");
    for(int i = 0; i < network_count; i++) {
        printf("%-32s | %s\n", networks[i].ssid, networks[i].signal_strength);
    }
    
    if (network_count == 0) {
        printf("No Wireless Networks found.\n");
    }
    
    return 0;
}