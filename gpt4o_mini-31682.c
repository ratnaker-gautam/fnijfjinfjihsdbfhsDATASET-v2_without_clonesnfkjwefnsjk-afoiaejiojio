//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <linux/if_ether.h>
#include <linux/if_packet.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <net/ethernet.h>
#include <netinet/ether.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <errno.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define WIFI_SSID_MAX_LEN 32

struct wifi_network {
    char ssid[WIFI_SSID_MAX_LEN];
    unsigned char bssid[ETH_ALEN];
    char channel[3];
};

void print_networks(struct wifi_network *networks, int count) {
    printf("\n%-30s %-17s %s\n", "SSID", "BSSID", "Channel");
    printf("-----------------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-30s %02x:%02x:%02x:%02x:%02x:%02x %s\n",
            networks[i].ssid,
            networks[i].bssid[0], networks[i].bssid[1],
            networks[i].bssid[2], networks[i].bssid[3],
            networks[i].bssid[4], networks[i].bssid[5],
            networks[i].channel);
    }
}

int scan_wifi_networks() {
    int sockfd;
    struct ifreq ifr;
    unsigned char buffer[BUFFER_SIZE];
    
    // Create raw socket for sniffing
    if ((sockfd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL))) == -1) {
        perror("socket");
        return -1;
    }

    // Set interface to monitor mode
    strcpy(ifr.ifr_name, "wlan0"); 
    if (ioctl(sockfd, SIOCGIFFLAGS, &ifr) == -1) {
        perror("ioctl");
        close(sockfd);
        return -1;
    }

    // Enable the interface for raw access
    ifr.ifr_flags |= IFF_PROMISC;
    if (ioctl(sockfd, SIOCSIFFLAGS, &ifr) == -1) {
        perror("ioctl");
        close(sockfd);
        return -1;
    }

    printf("Scanning for WiFi networks...\n");

    struct wifi_network networks[50];
    int network_count = 0;

    // Sniff packets
    while (1) {
        ssize_t data_size = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, NULL, NULL);
        if (data_size < 0) {
            perror("recvfrom");
            close(sockfd);
            return -1;
        }

        // Check for management packets (like probe request and beacons)
        struct ethhdr *eth = (struct ethhdr *)buffer;
        if (ntohs(eth->h_proto) == ETH_P_AARP) {
            continue;  // Skip AARP
        }

        unsigned char *payload = buffer + sizeof(struct ethhdr);
        // Handle specific WiFi frames here (not fully parsed)
        // Only a mock example for demonstration purposes.
        if (payload[0] == 0x00) { // Mock condition for a WiFi packet
            // Fill network information for the example
            strncpy(networks[network_count].ssid, "Example_SSID", WIFI_SSID_MAX_LEN);
            memcpy(networks[network_count].bssid, eth->h_source, ETH_ALEN);
            snprintf(networks[network_count].channel, 3, "%d", rand() % 14 + 1); // Random channel
            
            network_count++;
            if (network_count >= 50) break; // avoid overflow for demo
        }

        // Simulating delay
        usleep(50000);
    }

    print_networks(networks, network_count);

    // Clean up
    ifr.ifr_flags &= ~IFF_PROMISC;
    ioctl(sockfd, SIOCSIFFLAGS, &ifr);
    close(sockfd);
    return 0;
}

int main() {
    srand(time(NULL)); // Seed for random channel generation
    return scan_wifi_networks();
}