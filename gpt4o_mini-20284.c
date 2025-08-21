//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SSID_LEN 32
#define MAX_CMD_LEN 128

typedef struct {
    char ssid[MAX_SSID_LEN];
    int signal_strength;
} WifiNetwork;

void get_wifi_info(WifiNetwork *network);
void parse_signal_strength(const char *output, WifiNetwork *network);
void display_network_info(const WifiNetwork *network);
void clear_buffer(char *buffer, size_t size);
void handle_error(const char *message);

int main() {
    WifiNetwork network;

    get_wifi_info(&network);
    display_network_info(&network);

    return 0;
}

void get_wifi_info(WifiNetwork *network) {
    char command[MAX_CMD_LEN];
    char buffer[256];

    // Prepare the command to get Wi-Fi information
    snprintf(command, sizeof(command), "iwconfig 2>&1");

    // Execute the command and read output
    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        handle_error("Failed to run command");
    }

    clear_buffer(buffer, sizeof(buffer));
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        parse_signal_strength(buffer, network);
    }

    pclose(fp);
}

void parse_signal_strength(const char *output, WifiNetwork *network) {
    if (strstr(output, "ESSID:") != NULL) {
        char *essid_start = strstr(output, "ESSID:\"") + 8;
        char *essid_end = strstr(essid_start, "\"");
        if (essid_end != NULL) {
            size_t length = essid_end - essid_start;
            strncpy(network->ssid, essid_start, length);
            network->ssid[length] = '\0';
        }
    }

    if (strstr(output, "Signal level=") != NULL) {
        sscanf(strstr(output, "Signal level="), "Signal level=%d", &network->signal_strength);
    }
}

void display_network_info(const WifiNetwork *network) {
    if (strlen(network->ssid) > 0) {
        printf("Connected to SSID: %s\n", network->ssid);
        printf("Signal Strength: %d dBm\n", network->signal_strength);
    } else {
        printf("No Wi-Fi connection found.\n");
    }
}

void clear_buffer(char *buffer, size_t size) {
    memset(buffer, 0, size);
}

void handle_error(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}