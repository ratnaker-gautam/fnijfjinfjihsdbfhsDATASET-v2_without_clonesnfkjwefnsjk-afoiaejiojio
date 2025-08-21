//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define MAX_BUFFER 1024

void displayNetworks(const char *output) {
    char *line;
    char *toFree;
    char *networkList[MAX_NETWORKS];
    int networkCount = 0;

    line = strtok_r(output, "\n", &toFree);
    
    printf("\n🎉 Scanning for wireless networks... 🎉\n\n");
    
    while (line != NULL && networkCount < MAX_NETWORKS) {
        if (strstr(line, "ESSID:") != NULL) {
            networkList[networkCount++] = strdup(line); // Save the network information
        }
        line = strtok_r(NULL, "\n", &toFree);
    }

    for (int i = 0; i < networkCount; i++) {
        printf("📡 Network %d: %s\n", i + 1, networkList[i]);
        free(networkList[i]); // Free the duplicated string
    }

    if (networkCount == 0) {
        printf("💔 No networks found. Try again later!\n");
    }
    
    printf("\n✨ Happy Surfing! ✨\n");
}

void scanWiFi() {
    FILE *fp;
    char buffer[MAX_BUFFER];
    char command[] = "sudo iwlist wlan0 scanning 2>/dev/null"; // Adjust wlan0 if needed

    printf("🔍 Running command: %s\n", command);
    fp = popen(command, "r");
    
    if (fp == NULL) {
        printf("🚨 Failed to run command! Please ensure your wireless interface is set correctly.\n");
        exit(1);
    }

    printf("🧾 Collecting output...\n");
    
    // Collect the output into a buffer
    char output[MAX_BUFFER * MAX_NETWORKS] = "";
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        strcat(output, buffer);
    }
    
    pclose(fp); // Close the process
    displayNetworks(output);
}

int main() {
    printf("🌟 Welcome to the Happy Wireless Scanner! 🌟\n");
    printf("This program will scan for wireless networks around you. Let's get started!\n");
    
    scanWiFi();

    return 0;
}