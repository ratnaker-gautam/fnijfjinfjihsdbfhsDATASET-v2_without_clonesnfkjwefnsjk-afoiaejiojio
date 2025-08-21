//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NETWORKS 20
#define MAX_SSID_LENGTH 32
#define MAX_BUFFER 1024

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength; // dBm
} WiFiNetwork;

void scan_networks(WiFiNetwork networks[], int *count) {
    FILE *fp;
    char command[MAX_BUFFER];
    char buffer[MAX_BUFFER];
    
    // Prepare command to scan for Wi-Fi networks
    snprintf(command, sizeof(command), "nmcli -t -f SSID,SIGNAL dev wifi");
    
    // Open the command for reading
    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }
    
    // Read the output a line at a time and parse it
    *count = 0;
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        char *ssid = strtok(buffer, ":");
        char *signal = strtok(NULL, ":");
        if (ssid != NULL && signal != NULL) {
            snprintf(networks[*count].ssid, MAX_SSID_LENGTH, "%s", ssid);
            networks[*count].signal_strength = atoi(signal);
            (*count)++;
            if (*count >= MAX_NETWORKS) break;
        }
    }
    
    // Close the command stream
    pclose(fp);
}

void display_networks(const WiFiNetwork networks[], int count) {
    printf("\n\n~*~*~*~*~*~*~*~*~*~*~\n");
    printf("   Wi-Fi Love Affair   \n");
    printf("~*~*~*~*~*~*~*~*~*~*~\n\n");
    
    if (count == 0) {
        printf("I searched far and wide...\n");
        printf("Yet no networks found for me to sigh.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("SSID: %-32s Signal: %d dBm\n", networks[i].ssid, networks[i].signal_strength);
        sleep(1);
    }
    
    printf("\nAlas, dear networks, my heart doth yearn,\n");
    printf("For your waves of love – my spirit to burn.\n");
}

int main() {
    WiFiNetwork networks[MAX_NETWORKS];
    int count = 0;

    printf("As I linger in the silence, await the sweet embrace of connectivity...\n");
    sleep(2);
    
    scan_networks(networks, &count);
    
    display_networks(networks, count);
    
    printf("\n\nSo let the signals guide us, like stars overhead,\n");
    printf("In the dance of frequencies, where our spirits are wed.\n");
    
    return 0;
}