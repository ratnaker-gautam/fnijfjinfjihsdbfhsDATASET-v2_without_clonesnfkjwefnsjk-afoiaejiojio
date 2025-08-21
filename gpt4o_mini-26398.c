//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHANNEL 14  // Maximum channels for 2.4GHz band

void scan_networks(int channel) {
    if (channel > MAX_CHANNEL) {
        return;  // Base case: end of channels reached
    }

    char command[100];
    snprintf(command, sizeof(command), "sudo iwlist wlan0 scanning | grep -E 'Cell |ESSID:' | awk '{print $2;}' > networks_channel_%d.txt", channel);
    system(command);  // Scan the current channel
    
    // Recursively call the function for the next channel
    scan_networks(channel + 1);
}

void display_results() {
    char result_command[200];
    FILE *fp;
    
    printf("Displaying results of scanned networks...\n");
    for (int i = 1; i <= MAX_CHANNEL; i++) {
        snprintf(result_command, sizeof(result_command), "cat networks_channel_%d.txt", i);
        printf("Channel %d:\n", i);
        fp = popen(result_command, "r");
        if (fp == NULL) {
            printf("Failed to run command\n");
            continue;
        }
        
        char path[1035];
        while (fgets(path, sizeof(path)-1, fp) != NULL) {
            printf("%s", path);
        }
        pclose(fp);
        printf("\n");
    }
}

int main() {
    printf("Wireless Network Scanner\n");
    printf("========================\n");

    // Start scanning from channel 1 to MAX_CHANNEL
    scan_networks(1);

    // Display the results after scanning
    display_results();

    return 0;
}