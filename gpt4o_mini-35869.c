//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>
#include <sys/ioctl.h>
#include <net/ethernet.h>
#include <linux/wireless.h>
#include <netinet/in.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024
#define MAX_SIGNALS 20

typedef struct {
    char ssid[32];
    char bssid[18];
    int signal_strength; // In dBm
} WiFiSignal;

void clear_terminal() {
    printf("\033[H\033[J"); // ANSI escape code to clear terminal
}

void display_signals(WiFiSignal signals[], int count) {
    clear_terminal();
    printf("Wi-Fi Signal Strength Analyzer\n");
    printf("---------------------------------\n");
    printf("%-32s | %-17s | Signal Strength (dBm)\n", "SSID", "BSSID");
    printf("---------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-32s | %-17s | %d dBm\n", signals[i].ssid, signals[i].bssid, signals[i].signal_strength);
    }
    
    printf("---------------------------------\n");
}

void read_wifi_signals(WiFiSignal signals[], int *count) {
    FILE *fp = popen("nmcli -t -f SSID,BSSID,SIGNAL dev wifi", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    char buffer[BUFFER_SIZE];
    int index = 0;

    while (fgets(buffer, sizeof(buffer), fp) != NULL && index < MAX_SIGNALS) {
        sscanf(buffer, "%31[^:]:%17[^:]:%d", signals[index].ssid, signals[index].bssid, &signals[index].signal_strength);
        index++;
    }
    
    *count = index;

    pclose(fp);
}

void sort_signals_by_strength(WiFiSignal signals[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (signals[i].signal_strength < signals[j].signal_strength) {
                WiFiSignal temp = signals[i];
                signals[i] = signals[j];
                signals[j] = temp;
            }
        }
    }
}

void signal_strength_description(int signal_strength) {
    if (signal_strength > -50) {
        printf("Excellent signal!\n");
    } else if (signal_strength > -60) {
        printf("Good signal.\n");
    } else if (signal_strength > -70) {
        printf("Fair signal.\n");
    } else if (signal_strength > -80) {
        printf("Weak signal.\n");
    } else {
        printf("Very weak signal.\n");
    }
}

int main() {
    WiFiSignal signals[MAX_SIGNALS];
    int signal_count = 0;

    while (1) {
        read_wifi_signals(signals, &signal_count);
        sort_signals_by_strength(signals, signal_count);
        display_signals(signals, signal_count);
        
        if (signal_count > 0) {
            printf("\nSignal Description for the Best Signal (%s):\n", signals[0].ssid);
            signal_strength_description(signals[0].signal_strength);
        }
        
        printf("\nRefreshing in 5 seconds...\n");
        sleep(5);
    }

    return 0;
}