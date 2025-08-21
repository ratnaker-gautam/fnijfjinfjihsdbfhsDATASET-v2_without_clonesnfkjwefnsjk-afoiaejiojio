//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <linux/wireless.h>
#include <netinet/in.h>
#include <sys/ioctl.h>
#include <errno.h>

#define MAX_SSID_LEN 32
#define MAX_NETWORKS 100

typedef struct {
    char ssid[MAX_SSID_LEN + 1];
    int signalStrength;
} Network;

void scan_networks(Network networks[], int *network_count) {
    int sockfd;
    struct iwreq req;
    struct iw_scan_req scan_req;

    // Creating socket for wireless interface
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("Socket creation failed");
        return;
    }

    memset(&req, 0, sizeof(req));
    strcpy(req.ifr_name, "wlan0");  
    memset(&scan_req, 0, sizeof(scan_req));

    // Perform the scan
    if (ioctl(sockfd, SIOCSIWSCAN, &req) < 0) {
        perror("ioctl SIOCSIWSCAN failed");
        close(sockfd);
        return;
    }

    usleep(1000000); // Wait for scan to complete

    // Retrieve scanning results
    if (ioctl(sockfd, SIOCGIWSCAN, &req) < 0) {
        perror("ioctl SIOCGIWSCAN failed");
        close(sockfd);
        return;
    }

    // Parse scan results
    struct iw_event iwe;
    char buffer[4096];
    memset(buffer, 0, sizeof(buffer));

    // Get scan results
    if (ioctl(sockfd, SIOCGIWSCAN, buffer) < 0) {
        perror("ioctl SIOCGIWSCAN failed");
        close(sockfd);
        return;
    }

    // Extract individual networks from buffer
    int i = 0;
    while (i < sizeof(buffer)) {
        memcpy(&iwe, buffer + i, sizeof(iwe));

        if (iwe.cmd == SIOCGIWAP) {
            break; // No more access points
        }

        switch (iwe.cmd) {
            case IWEVCUSTOM:
                // Check for SSID
                if (strncmp(iwe.u.data.pointer, "SSID", 4) == 0) {
                    strncpy(networks[*network_count].ssid, (char *)&iwe.u.data.pointer[5], MAX_SSID_LEN);
                    networks[*network_count].signalStrength = iwe.u.data.flags; // Assuming signal strength comes here
                    (*network_count)++;
                }
                break;
            default:
                break;
        }
        i += iwe.len + sizeof(iwe);
    }
    close(sockfd);
}

void display_networks(Network networks[], int network_count) {
    printf("Available Networks:\n");
    printf("%-32s %s\n", "SSID", "Signal Strength (dBm)");

    for (int i = 0; i < network_count; i++) {
        printf("%-32s %d\n", networks[i].ssid, networks[i].signalStrength);
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int network_count = 0;

    printf("Scanning for wireless networks...\n");
    scan_networks(networks, &network_count);
    
    if (network_count > 0) {
        display_networks(networks, network_count);
    } else {
        printf("No networks found.\n");
    }

    return 0;
}