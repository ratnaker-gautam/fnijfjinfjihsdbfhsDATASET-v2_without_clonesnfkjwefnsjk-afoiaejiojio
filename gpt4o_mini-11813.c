//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <linux/wireless.h>
#include <sys/ioctl.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_NETWORKS 50
#define BUFFER_SIZE 1024

struct Network {
    char ssid[32];
    int signal_strength;
};

void print_networks(struct Network networks[], int count) {
    printf("Detected Networks:\n");
    printf("%-32s %s\n", "SSID", "Signal Strength (dBm)");
    printf("----------------------------------------------\n");
    for (int i = 0; i < count; ++i) {
        printf("%-32s %d\n", networks[i].ssid, networks[i].signal_strength);
    }
}

int scan_networks(struct Network networks[]) {
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return -1;
    }

    struct iwreq wreq;
    memset(&wreq, 0, sizeof(struct iwreq));
    strncpy(wreq.ifr_name, "wlan0", IFNAMSIZ - 1);

    if (ioctl(sockfd, SIOCGIWAP, &wreq) < 0) {
        perror("Failed to get AP list");
        close(sockfd);
        return -1;
    }

    // Simulated network scanning (for demonstration)
    int network_count = 0;
    for (int i = 0; i < MAX_NETWORKS; ++i) {
        // Mock data for networks
        snprintf(networks[i].ssid, sizeof(networks[i].ssid), "Network_%d", i + 1);
        networks[i].signal_strength = -50 - (i * 5); // Simulated signal strength
        network_count++;
        if (network_count >= MAX_NETWORKS) break; // Limit scanning as per MAX_NETWORKS
    }

    close(sockfd);
    return network_count;
}

int main() {
    struct Network networks[MAX_NETWORKS];
    int network_count = scan_networks(networks);

    if (network_count > 0) {
        print_networks(networks, network_count);
    } else {
        printf("No networks found or an error occurred during scanning.\n");
    }
    
    return 0;
}