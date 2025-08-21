//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NETWORKS 256
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[32];
    int signal_level;
} WiFiNetwork;

// Function to execute shell command and store results
void executeCommand(const char *command, char *output, int bufferSize) {
    FILE *fp;
    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    // Read the output a line at a time - output it.
    fgets(output, bufferSize, fp);
    
    pclose(fp);
}

// Function to parse the command output and get network information
int parseNetworks(const char *output, WiFiNetwork networks[]) {
    int count = 0;
    char *line = strtok((char *)output, "\n");
    
    while (line != NULL && count < MAX_NETWORKS) {
        if (strstr(line, "ESSID:") != NULL) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[count].ssid);
        }
        if (strstr(line, "Signal level=") != NULL) {
            sscanf(line, " Signal level=%d", &networks[count].signal_level);
            count++;
        }
        line = strtok(NULL, "\n");
    }
    
    return count;
}

// Function to display the scanned networks
void displayNetworks(WiFiNetwork networks[], int count) {
    printf("%-32s %s\n", "SSID", "Signal Strength (dBm)");
    printf("------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-32s %d\n", networks[i].ssid, networks[i].signal_level);
    }
}

int main() {
    char command[256];
    char output[BUFFER_SIZE];
    WiFiNetwork networks[MAX_NETWORKS];
    
    // Command to scan for wireless networks
    snprintf(command, sizeof(command), "sudo iwlist scan 2>/dev/null");
    
    // Execute the command and get the output
    executeCommand(command, output, sizeof(output));
    
    // Parse the output to gather network information
    int networkCount = parseNetworks(output, networks);
    
    // Display available networks
    displayNetworks(networks, networkCount);
    
    return 0;
}