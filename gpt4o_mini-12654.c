//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define COMMAND "sudo iwlist scan"

typedef struct {
    char ssid[100];
    char mac[18];
    char encryption[50];
    int signal_strength;
} WiFiNetwork;

void parse_network_data(const char* line, WiFiNetwork* network) {
    if (strstr(line, "ESSID:")) {
        sscanf(line, " ESSID:\"%[^\"]\"", network->ssid);
    } else if (strstr(line, "Address:")) {
        sscanf(line, " Address: %s", network->mac);
    } else if (strstr(line, "Quality=")) {
        sscanf(line, " Quality=%d", &network->signal_strength);
        network->signal_strength = (network->signal_strength >> 16) & 0xFF; // Get quality from the signal
    } else if (strstr(line, "Encryption key:")) {
        sscanf(line, " Encryption key:%s", network->encryption);
    }
}

void display_network_info(WiFiNetwork* networks, int network_count) {
    printf("\nAvailable Wireless Networks:\n");
    printf("%-30s %-20s %-50s %-15s\n", "SSID", "MAC Address", "Encryption", "Signal Strength");
    printf("--------------------------------------------------------------------------------------\n");
    for (int i = 0; i < network_count; i++) {
        printf("%-30s %-20s %-50s %-15d\n", 
                networks[i].ssid, 
                networks[i].mac, 
                networks[i].encryption, 
                networks[i].signal_strength);
    }
}

int main() {
    FILE* fp = popen(COMMAND, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    char buffer[BUFFER_SIZE];
    WiFiNetwork networks[50];
    int network_count = 0;
    
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "Cell ")) {
            if (network_count < 50) {
                network_count++;
            }
            continue;
        }
        if (network_count > 0) {
            parse_network_data(buffer, &networks[network_count - 1]);
        }
    }

    pclose(fp);

    display_network_info(networks, network_count);
    return 0;
}