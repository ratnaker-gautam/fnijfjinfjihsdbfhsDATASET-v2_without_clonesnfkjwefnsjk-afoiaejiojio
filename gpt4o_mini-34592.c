//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <linux/wireless.h>
#include <fcntl.h>
#include <sys/ioctl.h>

#define MAX_SSID_LEN 32
#define MAX_NETWORKS 128

typedef struct {
    char ssid[MAX_SSID_LEN+1];
    int signal_strength; // in dBm
} Network;

void scan_networks(Network networks[], int *network_count) {
    int sockfd;
    struct iwreq wrq;
    struct iw_scan_req scanreq;
    char buffer[4096];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Specify the network interface (e.g., "wlan0")
    strncpy(wrq.ifr_name, "wlan0", IFNAMSIZ);
    memset(&scanreq, 0, sizeof(scanreq));

    // Start the scanning process
    if (ioctl(sockfd, SIOCSIWSCAN, &wrq) < 0) {
        perror("Failed to start scan");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    sleep(2); // Allow some time for scans to be collected

    // Retrieve the scan results
    memset(buffer, 0, sizeof(buffer));
    strncpy(wrq.ifr_name, "wlan0", IFNAMSIZ);
    wrq.u.data.pointer = buffer;
    wrq.u.data.length = sizeof(buffer);
    if (ioctl(sockfd, SIOCGIWSCAN, &wrq) < 0) {
        perror("Failed to get scan results");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    close(sockfd);

    // Parse and store the networks
    *network_count = 0;
    struct iw_event iwe;
    char *pos = buffer;
    int remaining = sizeof(buffer);

    while (remaining > sizeof(iwe)) {
        memcpy(&iwe, pos, sizeof(iwe));
        pos += sizeof(iwe);
        remaining -= sizeof(iwe);

        if (iwe.cmd == SIOCGIWAP) {
            // Skip to the SSID extraction since we're interested in that
            char ssid[MAX_SSID_LEN];
            memcpy(ssid, iwe.u.essid.pointer, iwe.u.essid.length);
            ssid[iwe.u.essid.length] = '\0';

            if (*network_count < MAX_NETWORKS) {
                // Add network details
                strncpy(networks[*network_count].ssid, ssid, MAX_SSID_LEN);
                networks[*network_count].signal_strength = iwe.u.freq.m; // Assume m is signal strength
                (*network_count)++;
            }
        }
    }
}

void display_networks(Network networks[], int network_count) {
    printf("Available Wireless Networks:\n");
    printf("%-32s %s\n", "SSID", "Signal Strength (dBm)");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < network_count; i++) {
        printf("%-32s %d\n", networks[i].ssid, networks[i].signal_strength);
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int network_count = 0;

    printf("Scanning for wireless networks...\n");
    scan_networks(networks, &network_count);
    display_networks(networks, network_count);

    return 0;
}