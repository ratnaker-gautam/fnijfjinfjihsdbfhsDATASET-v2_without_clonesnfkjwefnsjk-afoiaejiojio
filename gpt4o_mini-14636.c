//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <errno.h>
#include <linux/wireless.h>
#include <netinet/in.h>
#include <sys/ioctl.h>
#include <ifaddrs.h>

#define BUFFER_SIZE 1024

// Structure to hold network information
typedef struct {
    char ssid[32];
    int signal_level;
    int frequency;
} WiFiNetwork;

// Function to scan available wireless networks
int scan_wifi_networks(WiFiNetwork networks[]) {
    int sockfd;
    struct iwreq wrq;
    struct ifconf ifc;
    char buffer[BUFFER_SIZE];
    int num_networks = 0;

    // Create a socket for network communication
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Failed to open socket");
        return -1;
    }

    // Get list of interfaces and filter for wireless ones
    ifc.ifc_len = BUFFER_SIZE;
    ifc.ifc_req = (struct ifreq *)buffer;
    if (ioctl(sockfd, SIOCGIFCONF, &ifc) == -1) {
        perror("Failed to get interface configuration");
        close(sockfd);
        return -1;
    }

    // Loop through interfaces to find wireless ones
    for (int i = 0; i < ifc.ifc_len / sizeof(struct ifreq); i++) {
        strcpy(wrq.ifr_name, ifc.ifc_req[i].ifr_name);

        // Check if interface is wireless
        if (ioctl(sockfd, SIOCGIWNAME, &wrq) >= 0) {
            // Fetch wireless network details
            struct iw_scan_req scan_req;
            memset(&scan_req, 0, sizeof(scan_req));
            scan_req.essid_len = 0;

            // Start scanning
            if (ioctl(sockfd, SIOCSIWSCAN, &wrq) == 0) {
                sleep(2); // Give it time to find networks
                struct iw_event iwe;

                // Read results
                while (1) {
                    memset(&iwe, 0, sizeof(iwe));
                    if (ioctl(sockfd, SIOCGIWSCAN, &wrq) < 0) {
                        break;
                    }

                    // Extract network information
                    if (iwe.cmd == SIOCGIWAP) {
                        strncpy(networks[num_networks].ssid, wrq.u.ap_addr.sa_data, 32);
                        networks[num_networks].signal_level = (rand() % 100); // Simulated value
                        networks[num_networks].frequency = 2400; // Default frequency in MHz

                        num_networks++;
                    }

                    if (num_networks >= 10) {
                        break; // Limit to 10 networks max
                    }
                }
            }
        }
    }

    close(sockfd);
    return num_networks;
}

// Function to display scanned networks
void display_networks(WiFiNetwork networks[], int count) {
    printf("\n=== Available WiFi Networks ===\n");
    printf("| %-32s | %-14s | %-10s |\n", "SSID", "Signal Level (%)", "Frequency (MHz)");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("| %-32s | %-14d | %-10d |\n",
               networks[i].ssid,
               networks[i].signal_level,
               networks[i].frequency);
    }
    printf("-------------------------------------------------------------\n");
}

int main() {
    WiFiNetwork networks[10];
    int count = scan_wifi_networks(networks);

    if (count < 0) {
        printf("Network scan failed.\n");
        return 1;
    }

    display_networks(networks, count);
    return 0;
}