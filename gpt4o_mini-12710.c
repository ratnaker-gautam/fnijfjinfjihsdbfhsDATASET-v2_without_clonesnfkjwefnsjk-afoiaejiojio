//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_INTERFACES 10
#define BUFFER_SIZE 256

typedef struct {
    char iface_name[BUFFER_SIZE];
    int signal_strength; // in dBm
} WiFiInterface;

int get_wifi_signal_strength(WiFiInterface *iface) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "grep -i '%s' /proc/net/wireless | awk '{print $3}' | cut -d '.' -f 1", iface->iface_name);
    FILE *fp = popen(command, "r");

    if (!fp) {
        perror("popen failed");
        return -1;
    }

    char result[BUFFER_SIZE];
    if (fgets(result, sizeof(result), fp) != NULL) {
        iface->signal_strength = atoi(result) - 90; // Convert to dBm
    } else {
        iface->signal_strength = 0; // Default if no signal
    }

    pclose(fp);
    return 0;
}

void display_signal_strength(WiFiInterface ifaces[], int count) {
    printf("\nWi-Fi Signal Strength Analyzer\n");
    printf("--------------------------------\n");
    printf("| Interface Name | Signal Strength (dBm) |\n");
    printf("-------------------------------------------\n");
    
    for (int i = 0; i < count; ++i) {
        printf("| %-15s | %-21d |\n", ifaces[i].iface_name, ifaces[i].signal_strength);
    }
    
    printf("-------------------------------------------\n");
}

void list_wifi_interfaces(WiFiInterface ifaces[], int *count) {
    FILE *fp = popen("iw dev | grep Interface | awk '{print $2}'", "r");

    if (!fp) {
        perror("popen failed");
        return;
    }

    *count = 0;
    while (fgets(ifaces[*count].iface_name, sizeof(ifaces[0].iface_name), fp) != NULL) {
        ifaces[*count].iface_name[strcspn(ifaces[*count].iface_name, "\n")] = '\0'; // Remove newline
        (*count)++;
        if (*count >= MAX_INTERFACES) {
            break; // Safety check
        }
    }

    pclose(fp);
}

int main() {
    WiFiInterface ifaces[MAX_INTERFACES];
    int count = 0;

    list_wifi_interfaces(ifaces, &count);

    for (int i = 0; i < count; ++i) {
        if (get_wifi_signal_strength(&ifaces[i]) != 0) {
            fprintf(stderr, "Failed to retrieve signal strength for %s\n", ifaces[i].iface_name);
        }
    }

    display_signal_strength(ifaces, count);
    
    return 0;
}