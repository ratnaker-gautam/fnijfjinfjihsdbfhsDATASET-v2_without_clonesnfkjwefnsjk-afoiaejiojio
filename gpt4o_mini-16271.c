//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#define MAX_SIGNALS 50
#define BUFFER_SIZE 1024
#define SSID_SIZE 32

typedef struct {
    char ssid[SSID_SIZE];
    int signal_strength;
} WiFiSignal;

void parse_signal_info(const char *line, WiFiSignal *signal) {
    char *token;
    
    // Extract SSID
    token = strtok((char *)line, "\t");
    if (token) {
        strncpy(signal->ssid, token, SSID_SIZE);
    }

    // Extract Signal Strength
    token = strtok(NULL, "\t");
    if (token) {
        signal->signal_strength = atoi(token);
    }
}

void print_signals(WiFiSignal *signals, int count) {
    printf("\n%-32s | %s\n", "SSID", "Signal Strength (dBm)");
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-32s | %d\n", signals[i].ssid, signals[i].signal_strength);
    }
}

int get_wifi_signals(WiFiSignal *signals) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    int count = 0;

    // Using iwlist for scanning Wi-Fi signals
    fp = popen("iwlist scan 2>/dev/null | grep -E 'Cell|Quality'", "r");
    if (fp == NULL) {
        perror("Error executing iwlist");
        return -1;
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "Cell")) {
            // Skip first line, as it will not have signal strength
            continue;
        }

        if (count >= MAX_SIGNALS) {
            break;
        }
        
        parse_signal_info(buffer, &signals[count]);
        count++;
    }

    pclose(fp);
    return count;
}

void sort_signals(WiFiSignal *signals, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (signals[j].signal_strength < signals[j + 1].signal_strength) {
                // Swap signals
                WiFiSignal temp = signals[j];
                signals[j] = signals[j + 1];
                signals[j + 1] = temp;
            }
        }
    }
}

int main() {
    WiFiSignal signals[MAX_SIGNALS];
    int signal_count;

    printf("Wi-Fi Signal Strength Analyzer\n");
    printf("===============================\n");

    signal_count = get_wifi_signals(signals);
    if (signal_count < 0) {
        return EXIT_FAILURE;
    }

    sort_signals(signals, signal_count);
    print_signals(signals, signal_count);

    return EXIT_SUCCESS;
}