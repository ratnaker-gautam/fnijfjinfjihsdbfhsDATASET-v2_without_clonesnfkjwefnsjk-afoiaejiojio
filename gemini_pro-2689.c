//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define UNUSED(x) ((void)x)
#define MAX_SSID_LENGTH 32
#define MAX_SIGNAL_STRENGTH_VALUE 100

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength;
} wifi_network_info;

int compare_wifi_network_info(const void *a, const void *b) {
    const wifi_network_info *network_info_a = (const wifi_network_info *)a;
    const wifi_network_info *network_info_b = (const wifi_network_info *)b;

    return strcmp(network_info_a->ssid, network_info_b->ssid);
}

int main(int argc, char *argv[]) {
    UNUSED(argc);
    UNUSED(argv);

    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of 100 random Wi-Fi network info structs
    wifi_network_info networks[100];
    for (int i = 0; i < 100; i++) {
        // Generate a random SSID
        for (int j = 0; j < MAX_SSID_LENGTH; j++) {
            networks[i].ssid[j] = (char)(rand() % 26 + 'a');
        }
        networks[i].ssid[MAX_SSID_LENGTH - 1] = '\0';

        // Generate a random signal strength value
        networks[i].signal_strength = rand() % MAX_SIGNAL_STRENGTH_VALUE;
    }

    // Sort the array by SSID
    qsort(networks, 100, sizeof(wifi_network_info), compare_wifi_network_info);

    // Print the array
    for (int i = 0; i < 100; i++) {
        printf("%s: %d\n", networks[i].ssid, networks[i].signal_strength);
    }

    return 0;
}