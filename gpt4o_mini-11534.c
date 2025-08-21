//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define SSID_LENGTH 50
#define SIGNAL_LENGTH 10

typedef struct {
    char ssid[SSID_LENGTH];
    int signal_strength;
} WifiNetwork;

void execute_command(const char *command, char *output, int size) {
    FILE *fp;
    if ((fp = popen(command, "r")) == NULL) {
        perror("Failed to run command");
        exit(1);
    }
    fgets(output, size, fp);
    pclose(fp);
}

void parse_wifi_info(char *output, WifiNetwork networks[], int *count) {
    char *line = strtok(output, "\n");
    while (line != NULL) {
        if (strstr(line, "SSID") != NULL) {
            sscanf(line, "  *  %49[^\n]", networks[*count].ssid);
        } else if (strstr(line, "SIGNAL") != NULL) {
            int strength;
            sscanf(line, "    %d", &strength);
            networks[*count].signal_strength = strength;
            (*count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void sort_wifi_networks(WifiNetwork networks[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (networks[i].signal_strength < networks[j].signal_strength) {
                WifiNetwork temp = networks[i];
                networks[i] = networks[j];
                networks[j] = temp;
            }
        }
    }
}

void display_wifi_networks(WifiNetwork networks[], int count) {
    printf("\nWi-Fi Network Signal Strengths:\n");
    printf("-------------------------------------------------\n");
    printf("%-30s | %s\n", "SSID", "Signal Strength (%)");
    printf("-------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-30s | %3d%%\n", networks[i].ssid, networks[i].signal_strength);
        int bars = networks[i].signal_strength / 10;
        printf("Signal: [");
        for (int j = 0; j < 10; j++) {
            if (j < bars) {
                printf("█");
            } else {
                printf(" ");
            }
        }
        printf("] %d\n", networks[i].signal_strength);
    }
    printf("-------------------------------------------------\n");
}

int main() {
    char command[] = "nmcli -t -f SSID,SIGNAL dev wifi";
    char output[1024];
    WifiNetwork networks[MAX_NETWORKS];
    int count = 0;

    execute_command(command, output, sizeof(output));
    parse_wifi_info(output, networks, &count);
    sort_wifi_networks(networks, count);
    display_wifi_networks(networks, count);

    return 0;
}