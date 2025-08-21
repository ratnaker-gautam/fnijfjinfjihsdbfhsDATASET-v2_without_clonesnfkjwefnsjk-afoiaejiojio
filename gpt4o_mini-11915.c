//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_INTERFACES 10
#define BUFFER_SIZE 256

// Structure to hold Wi-Fi interface details
typedef struct {
    char name[32];
    int signal_strength; // in dBm
} WifiInterface;

// Function prototypes
void list_wifi_interfaces(WifiInterface interfaces[], int *count);
void display_signal_strength(const WifiInterface interfaces[], int count);
void log_signal_strength(const WifiInterface interfaces[], int count);

int main() {
    WifiInterface interfaces[MAX_INTERFACES];
    int interface_count = 0;
    int choice;

    // List available Wi-Fi interfaces
    list_wifi_interfaces(interfaces, &interface_count);

    if (interface_count == 0) {
        printf("No Wi-Fi interfaces found.\n");
        return 1;
    }

    do {
        printf("\nWi-Fi Signal Strength Analyzer\n");
        printf("1. Display Wi-Fi Signal Strength\n");
        printf("2. Log Wi-Fi Signal Strength to file\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display_signal_strength(interfaces, interface_count);
                break;
            case 2:
                log_signal_strength(interfaces, interface_count);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please select again.\n");
                break;
        }
    } while (choice != 3);

    return 0;
}

// Function to list all Wi-Fi interfaces and their signal strength
void list_wifi_interfaces(WifiInterface interfaces[], int *count) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    int i = 0;

    // Execute 'iwconfig' command and read output
    fp = popen("iwconfig", "r");
    if (fp == NULL) {
        printf("Failed to run command.\n");
        exit(1);
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "IEEE 802.11")) {
            sscanf(buffer, "%s", interfaces[i].name);
            i++;
        } else if (strstr(buffer, "Signal level=") && i > 0) {
            sscanf(buffer, " Signal level=%d", &interfaces[i - 1].signal_strength);
        }
    }

    *count = i; // Update count of found interfaces
    pclose(fp);
}

// Function to display the signal strength of available Wi-Fi interfaces
void display_signal_strength(const WifiInterface interfaces[], int count) {
    printf("\nAvailable Wi-Fi Interfaces and Signal Strength:\n");
    printf("%-20s %-15s\n", "Interface", "Signal Strength (dBm)");
    printf("------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-20s %-15d\n", interfaces[i].name, interfaces[i].signal_strength);
    }
}

// Function to log signal strength to a file
void log_signal_strength(const WifiInterface interfaces[], int count) {
    FILE *log_file = fopen("wifi_signal_strength.log", "a");
    if (log_file == NULL) {
        printf("Error opening file for logging.\n");
        return;
    }

    // Get current timestamp
    time_t now;
    time(&now);
    fprintf(log_file, "Log Time: %s", ctime(&now)); // Write timestamp

    for (int i = 0; i < count; i++) {
        fprintf(log_file, "%s: %d dBm\n", interfaces[i].name, interfaces[i].signal_strength);
    }

    fprintf(log_file, "------------------------------------------\n");
    fclose(log_file);
    printf("Signal strength logged to 'wifi_signal_strength.log'.\n");
}