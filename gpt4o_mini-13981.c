//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_WIFIS 10
#define MAX_SSID_LEN 32
#define MAX_SIGNAL_LEN 5
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[MAX_SSID_LEN];
    char signal_strength[MAX_SIGNAL_LEN];
} WifiNetwork;

void fetch_wifi_info(WifiNetwork networks[], int *count) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    
    // Check if the command to scan wifi networks works properly
    if ((fp = popen("nmcli -f SSID,SIGNAL dev wifi", "r")) == NULL) {
        perror("popen failed");
        exit(EXIT_FAILURE);
    }

    // Read each line from the output
    *count = 0;
    while (fgets(buffer, sizeof(buffer), fp) != NULL && *count < MAX_WIFIS) {
        // Tokenize the line to get SSID and Signal
        char *ssid = strtok(buffer, " ");
        char *signal = strtok(NULL, " ");
        
        if (ssid && signal) {
            strcpy(networks[*count].ssid, ssid);
            strcpy(networks[*count].signal_strength, signal);
            (*count)++;
        }
    }

    // Close the pipe
    pclose(fp);
}

void display_wifi_info(WifiNetwork networks[], int count) {
    printf("\n=== Wi-Fi Signal Strength Analyzer ===\n");
    printf("| %-30s | %-10s |\n", "SSID", "Signal");
    printf("|--------------------------------------|------------|\n");
    
    for (int i = 0; i < count; i++) {
        printf("| %-30s | %s dBm  |\n", networks[i].ssid, networks[i].signal_strength);
    }
    printf("|--------------------------------------|------------|\n");
}

void analyze_signal_strength(char *signal_strength) {
    int signal_level = atoi(signal_strength);

    if (signal_level > -50) {
        printf("🎉 Excellent Signal! You're in the Wi-Fi Wonderland! 🎉\n");
    } else if (signal_level > -70) {
        printf("🌟 Good Signal! You can stream your favorite shows! 🌟\n");
    } else if (signal_level > -85) {
        printf("⚠️ Fair Signal! Might need to move closer! ⚠️\n");
    } else {
        printf("🚫 Poor Signal! You may need a Wi-Fi booster! 🚫\n");
    }
}

int main() {
    WifiNetwork networks[MAX_WIFIS];
    int count;
    
    printf("🚀 Scanning for Wi-Fi networks... Please wait!\n");
    fetch_wifi_info(networks, &count);
    display_wifi_info(networks, count);

    // Analyze each network's signal strength
    for (int i = 0; i < count; i++) {
        printf("Analyzing Signal Strength for: %s\n", networks[i].ssid);
        analyze_signal_strength(networks[i].signal_strength);
    }

    return 0;
}