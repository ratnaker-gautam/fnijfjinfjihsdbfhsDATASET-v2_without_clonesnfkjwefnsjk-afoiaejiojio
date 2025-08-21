//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SSID_LENGTH 32
#define MAX_WIFI_NETWORKS 10
#define MAX_WIFI_DATA 100

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength;
} wifi_network_t;

int main() {
    wifi_network_t wifi_networks[MAX_WIFI_NETWORKS];
    int num_networks = 0;
    char input_buffer[1024];
    char *token;

    // Initialize all networks to invalid state
    for (int i = 0; i < MAX_WIFI_NETWORKS; i++) {
        strcpy(wifi_networks[i].ssid, "");
        wifi_networks[i].signal_strength = 0;
    }

    // Read input from user
    printf("Enter Wi-Fi network data (ssid signal_strength):\n");
    fgets(input_buffer, sizeof(input_buffer), stdin);

    // Parse input and store in wifi_networks array
    token = strtok(input_buffer, " ");
    while (token!= NULL) {
        if (num_networks >= MAX_WIFI_NETWORKS) {
            printf("Error: Maximum number of networks reached.\n");
            exit(1);
        }
        strcpy(wifi_networks[num_networks].ssid, token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("Error: Invalid input format.\n");
            exit(1);
        }
        wifi_networks[num_networks].signal_strength = atoi(token);
        num_networks++;
        token = strtok(NULL, " ");
    }

    // Analyze signal strength and print results
    printf("\nWi-Fi Signal Strength Analysis:\n");
    for (int i = 0; i < num_networks; i++) {
        printf("Network %d: %s (%d)\n", i+1, wifi_networks[i].ssid, wifi_networks[i].signal_strength);
    }

    return 0;
}