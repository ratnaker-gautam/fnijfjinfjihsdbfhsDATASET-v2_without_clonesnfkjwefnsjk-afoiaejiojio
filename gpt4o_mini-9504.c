//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/if_ether.h>
#include <sys/ioctl.h>
#include <linux/wireless.h>
#include <arpa/inet.h>

void display_networks(const char *interface_name, int *count, int max_count) {
    if (*count >= max_count) {
        return; // Base case of recursion
    }
    
    struct iwreq req;
    memset(&req, 0, sizeof(req));

    // Open the socket
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set the interface to inspect
    strncpy(req.ifr_name, interface_name, IFNAMSIZ);
    
    // Scan for networks
    if (ioctl(sockfd, SIOCGIWSCAN, &req) < 0) {
        perror("Unable to initiate scan");
        close(sockfd);
        return; // Stop recursion if scan fails
    }

    struct iw_event iwe;
    char buf[IW_SCAN_MAX_DATA];

    // Read scan results
    for (int i = 0; i < IW_SCAN_MAX_DATA; ++i) {
        iwe.u.data.length = sizeof(buf);
        if (ioctl(sockfd, SIOCGIWSCAN, &req) < 0) {
            perror("Could not get scan results");
            break;
        }

        // Display network details
        printf("Network %d: ", *count + 1);
        printf("SSID: %s\n", buf); // Replace this with actual network name retrieval logic
        (*count)++;

        // Call recursively for next network
        display_networks(interface_name, count, max_count);
    }

    close(sockfd);
}

int main() {
    int count = 0;
    int max_count = 10; // Max networks to display
    const char *interface_name = "wlan0"; // Change as needed for your wireless interface

    printf("Scanning for wireless networks on %s...\n", interface_name);
    display_networks(interface_name, &count, max_count);

    printf("Total networks found: %d\n", count);
    return 0;
}