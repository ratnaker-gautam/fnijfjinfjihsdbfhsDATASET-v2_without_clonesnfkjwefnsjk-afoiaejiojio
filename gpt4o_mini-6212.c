//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 50
#define MAX_SSID_LENGTH 100
#define MAX_DEPTH 10

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength;
} Network;

void print_network(Network net) {
    printf("SSID: %s, Signal Strength: %ddBm\n", net.ssid, net.signal_strength);
}

int get_networks(Network networks[]) {
    FILE *fp;
    char command[] = "nmcli -t -f SSID,SIGNAL dev wifi";
    char result[255];
    int count = 0;

    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    while (fgets(result, sizeof(result), fp) != NULL) {
        if (count >= MAX_NETWORKS) {
            break;
        }

        char *ssid = strtok(result, ":");
        char *signal = strtok(NULL, ":");
        if (ssid && signal) {
            strncpy(networks[count].ssid, ssid, MAX_SSID_LENGTH);
            networks[count].signal_strength = atoi(signal);
            count++;
        }
    }

    pclose(fp);
    return count;
}

void display_networks(Network networks[], int count, int depth) {
    if (depth < 0) return;

    printf("Displaying networks at depth %d:\n", depth);
    for (int i = 0; i < count; i++) {
        print_network(networks[i]);
    }

    // Recursive call
    display_networks(networks, count, depth - 1);
}

int main() {
    Network networks[MAX_NETWORKS];
    int network_count = get_networks(networks);

    printf("Available Wi-Fi Networks:\n");
    for (int i = 0; i < network_count; i++) {
        print_network(networks[i]);
    }

    // Provide recursive display with a defined depth
    int depth = 2; // Change depth for more recursion
    display_networks(networks, network_count, depth);
    
    return 0;
}