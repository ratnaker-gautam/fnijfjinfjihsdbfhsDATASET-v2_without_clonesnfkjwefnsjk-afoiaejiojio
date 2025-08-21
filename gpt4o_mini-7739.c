//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold Wi-Fi network information
typedef struct {
    char ssid[50];
    char quality[10];
    int signal_level;
    float frequency;
} WiFiNetwork;

// Function to parse network information from the command output
void parseNetworkInfo(const char *line, WiFiNetwork *network) {
    // Example of line: "Cell 01 - Address: AA:BB:CC:DD:EE:FF\n   ESSID:"MyNetwork"\n   Quality=33/70  Signal level=-67 dBm  Frequency:2.412 GHz"
    sscanf(line, "Cell %*d - Address: %*s\n   ESSID:\"%[^\"]\"", network->ssid);
    
    // Extracting quality and signal level using regular expressions or string manipulation
    char *qualityPtr = strstr(line, "Quality");
    if (qualityPtr) {
        sscanf(qualityPtr, "Quality=%[^ ] Signal level=%d dBm", network->quality, &network->signal_level);
    }

    char *freqPtr = strstr(line, "Frequency");
    if (freqPtr) {
        sscanf(freqPtr, "Frequency:%f GHz", &network->frequency);
    }
}

// Function to execute shell command and analyze output
void analyzeSignalStrength() {
    FILE *fp;
    char path[1035];
    WiFiNetwork networks[20];
    int networkCount = 0;

    // Command to scan for Wi-Fi networks
    const char *cmd = "iwlist wlan0 scanning | grep -E 'Cell|ESSID|Quality|Signal level|Frequency'";

    // Open the command for reading
    fp = popen(cmd, "r");
    if (fp == NULL) {
        printf("Failed to run command\n");
        exit(1);
    }

    // Read the output a line at a time - output it.
    while (fgets(path, sizeof(path), fp) != NULL) {
        if (strstr(path, "Cell") != NULL && networkCount < 20) {
            parseNetworkInfo(path, &networks[networkCount]);
            networkCount++;
        }
    }

    // Close the command stream
    pclose(fp);

    // Print analyzed Wi-Fi networks
    printf("\nWi-Fi Signal Strength Analyzer\n");
    printf("-------------------------------------\n");
    printf("%-30s %-10s %-15s %-10s\n", "SSID", "Quality", "Signal Level (dBm)", "Frequency (GHz)");
    printf("-------------------------------------\n");

    for (int i = 0; i < networkCount; i++) {
        printf("%-30s %-10s %-15d %-10.2f\n",
               networks[i].ssid,
               networks[i].quality,
               networks[i].signal_level,
               networks[i].frequency);
    }
}

int main() {
    analyzeSignalStrength();
    return 0;
}