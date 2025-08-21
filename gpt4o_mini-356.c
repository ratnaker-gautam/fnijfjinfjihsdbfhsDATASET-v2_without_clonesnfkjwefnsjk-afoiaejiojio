//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <ctype.h>

#define MAX_INTERFACES 10
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[64];
    int signal_level;
} WiFiNetwork;

void clear_buffer(char *buffer, size_t size) {
    memset(buffer, 0, size);
}

int parse_wifi_data(const char *filename, WiFiNetwork *networks, int max_networks) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return -1;
    }

    char buffer[BUFFER_SIZE];
    int network_count = 0;

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        if (strncmp(buffer, "SSID:", 5) == 0) {
            if (network_count >= max_networks) break;
            clear_buffer(networks[network_count].ssid, sizeof(networks[network_count].ssid));
            sscanf(buffer + 5, "%63[^\n]", networks[network_count].ssid);
        }
        else if (strncmp(buffer, "Signal level:", 13) == 0) {
            if (network_count >= max_networks) break;
            sscanf(buffer + 13, "%d", &networks[network_count].signal_level);
            network_count++;
        }
    }

    fclose(file);
    return network_count;
}

void display_networks(WiFiNetwork *networks, int count) {
    if (count == 0) {
        printf("No Wi-Fi networks found.\n");
        return;
    }

    printf("\nAvailable Wi-Fi Networks:\n");
    printf("--------------------------------\n");
    printf("SSID                                   Signal Strength\n");
    printf("--------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-40s %d dBm\n", networks[i].ssid, networks[i].signal_level);
    }
    printf("--------------------------------\n");
}

void sort_networks(WiFiNetwork *networks, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (networks[i].signal_level < networks[j].signal_level) {
                WiFiNetwork temp = networks[i];
                networks[i] = networks[j];
                networks[j] = temp;
            }
        }
    }
}

void list_wifi_interfaces() {
    DIR *d;
    struct dirent *dir;
    d = opendir("/sys/class/net/");
    
    if (!d) {
        perror("Could not open net directory");
        return;
    }

    printf("Available Wi-Fi Interfaces:\n");
    while ((dir = readdir(d)) != NULL) {
        if (strncmp(dir->d_name, "wlan", 4) == 0) {
            printf("- %s\n", dir->d_name);
        }
    }
    closedir(d);
}

int main() {
    WiFiNetwork networks[MAX_INTERFACES];
    int network_count = 0;
    char interface[32];

    list_wifi_interfaces();
    printf("Enter the Wi-Fi interface name (e.g., wlan0): ");
    scanf("%31s", interface);

    char command[128];
    snprintf(command, sizeof(command), "nmcli -t -f ssid,signal dev wifi list > /tmp/wifi_data.txt");
    system(command);

    network_count = parse_wifi_data("/tmp/wifi_data.txt", networks, MAX_INTERFACES);
    
    sort_networks(networks, network_count);
    display_networks(networks, network_count);

    return 0;
}