//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define MAX_SSID_LENGTH 64
#define MAX_ENTRY 50

typedef struct WiFiEntry {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength; // in dBm
} WiFiEntry;

int parse_signal_strength(const char *line) {
    char *ptr;
    int signal_strength = strtol(line, &ptr, 10); // Convert string to integer
    return signal_strength;
}

void parse_wifi_info(char *buffer, WiFiEntry *entries, int *entry_count) {
    char *line = strtok(buffer, "\n");
    while (line != NULL && *entry_count < MAX_ENTRY) {
        if (strstr(line, "SSID")) {
            WiFiEntry entry;
            const char *ssid_start = strstr(line, ":") + 1;
            char *signal_start = strstr(line, "Signal:") + 7; // Find start of signal strength
            
            // Clean up entries
            sscanf(ssid_start, " %63[^\n]", entry.ssid);
            entry.signal_strength = parse_signal_strength(signal_start);
            entries[*entry_count] = entry;
            (*entry_count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void analyze_signal_strength(WiFiEntry *entries, int entry_count) {
    printf("Wi-Fi Signal Strength Analysis:\n");
    printf("---------------------------------\n");
    for (int i = 0; i < entry_count; i++) {
        printf("SSID: %-20s | Signal Strength: %3d dBm\n", entries[i].ssid, entries[i].signal_strength);
    }
}

void sort_entries(WiFiEntry *entries, int entry_count) {
    for (int i = 0; i < entry_count - 1; i++) {
        for (int j = i + 1; j < entry_count; j++) {
            if (entries[i].signal_strength < entries[j].signal_strength) {
                WiFiEntry temp = entries[i];
                entries[i] = entries[j];
                entries[j] = temp;
            }
        }
    }
}

void retrieve_wifi_info() {
    char command[] = "nmcli -f ssid,signal dev wifi";
    char buffer[BUFFER_SIZE];

    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    WiFiEntry entries[MAX_ENTRY];
    int entry_count = 0;

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        parse_wifi_info(buffer, entries, &entry_count);
    }

    pclose(fp);
    sort_entries(entries, entry_count);
    analyze_signal_strength(entries, entry_count);
}

int main() {
    // Wait for a few seconds before retrieving the Wi-Fi information
    sleep(2);
    printf("Starting Wi-Fi Signal Strength Analyzer...\n");
    retrieve_wifi_info();
    return 0;
}