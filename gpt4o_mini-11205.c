//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256
#define COMMAND "iwconfig 2>/dev/null"

void analyze_signal_strength(const char *line) {
    char *ptr = strstr(line, "Signal level=");
    if (ptr) {
        ptr += strlen("Signal level=");
        int signal_strength = atoi(ptr);
        if (signal_strength >= -30) {
            printf("Signal Strength: Excellent (%d dBm)\n", signal_strength);
        } else if (signal_strength >= -67) {
            printf("Signal Strength: Good (%d dBm)\n", signal_strength);
        } else if (signal_strength >= -70) {
            printf("Signal Strength: Fair (%d dBm)\n", signal_strength);
        } else {
            printf("Signal Strength: Poor (%d dBm)\n", signal_strength);
        }
    } else {
        printf("Signal level information not found!\n");
    }
}

void fetch_wifi_info() {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    int found_signal = 0;

    fp = popen(COMMAND, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(EXIT_FAILURE);
    }

    printf("Fetching Wi-Fi signal information...\n");
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "Signal level=")) {
            found_signal = 1;
            analyze_signal_strength(buffer);
        }
    }

    if (!found_signal) {
        printf("No Wi-Fi signal information available.\n");
    }

    pclose(fp);
}

int main() {
    printf("=== Wi-Fi Signal Strength Analyzer ===\n");
    fetch_wifi_info();
    return 0;
}