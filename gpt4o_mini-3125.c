//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_LENGTH 256
#define MAX_NETWORKS 100

typedef struct {
    char ssid[BUFFER_LENGTH];
    char mac_address[BUFFER_LENGTH];
    int signal_level;
} WirelessNetwork;

void clear_buffer() {
    while (getchar() != '\n');
}

void execute_scan(WirelessNetwork networks[], int *network_count) {
    FILE *fp;
    char command[] = "sudo iwlist scan | grep -E 'ESSID|Address|Signal level'";
    char buffer[BUFFER_LENGTH];
    char current_ssid[BUFFER_LENGTH] = "";
    int signal_level = 0;
    *network_count = 0;

    // Open a pipe to the command and check if it opened successfully
    if ((fp = popen(command, "r")) == NULL) {
        perror("Failed to run command");
        exit(EXIT_FAILURE);
    }

    // Read the output a line at a time
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Check for MAC address
        if (strstr(buffer, "Address:") != NULL) {
            sscanf(buffer, " Address: %s", networks[*network_count].mac_address);
        }
        // Check for SSID
        else if (strstr(buffer, "ESSID:") != NULL) {
            sscanf(buffer, " ESSID:\"%[^\"]\"", current_ssid);
            strcpy(networks[*network_count].ssid, current_ssid);
        }
        // Check for Signal level
        else if (strstr(buffer, "Signal level=") != NULL) {
            sscanf(buffer, " Signal level=%d", &signal_level);
            networks[*network_count].signal_level = signal_level;
            (*network_count)++;
        }
    }

    // Close the pipe
    pclose(fp);
}

void display_networks(const WirelessNetwork networks[], int network_count) {
    printf("\nAvailable Wireless Networks:\n");
    printf("%-20s %-20s Signal Level\n", "SSID", "MAC Address");
    printf("-------------------------------------------------------\n");
    
    for (int i = 0; i < network_count; i++) {
        printf("%-20s %-20s %d dBm\n", networks[i].ssid, networks[i].mac_address, networks[i].signal_level);
    }
}

int main() {
    WirelessNetwork networks[MAX_NETWORKS];
    int network_count = 0;

    printf("Wireless Network Scanner\n");
    printf("Note: This application requires sudo privileges to run.\n");
    printf("Press ENTER to initiate scan...\n");
    clear_buffer();

    execute_scan(networks, &network_count);
    display_networks(networks, network_count);

    return 0;
}