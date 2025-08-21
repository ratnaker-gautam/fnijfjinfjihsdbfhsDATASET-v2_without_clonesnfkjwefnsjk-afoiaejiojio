//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <net/ethernet.h>
#include <netpacket/packet.h>

// Defines the length of SSID
#define SSID_LENGTH 32
#define BUFFER_SIZE 2048

// Structure to hold information about a wireless network
typedef struct {
    char ssid[SSID_LENGTH];
    char bssid[18]; // MAC Address format (xx:xx:xx:xx:xx:xx)
    int signal_strength;
} WirelessNetwork;

// Function to print the network information
void print_network_info(WirelessNetwork *net, int index) {
    printf("Network %d:\n", index + 1);
    printf("  SSID: %s\n", net->ssid);
    printf("  BSSID: %s\n", net->bssid);
    printf("  Signal Strength: %d dBm\n", net->signal_strength);
}

// Function to scan for wireless networks
int scan_networks(WirelessNetwork *networks, int max_networks) {
    int sockfd;
    struct sockaddr_ll addr;
    unsigned char buffer[BUFFER_SIZE];
    
    // Create a raw socket for packet capture
    if ((sockfd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL))) < 0) {
        perror("Socket creation failed");
        return -1;
    }

    // Set the socket to receive packets
    memset(&addr, 0, sizeof(addr));
    addr.sll_family = AF_PACKET;
    addr.sll_protocol = htons(ETH_P_ALL);
    addr.sll_ifindex = 0; // Listen on all interfaces

    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("Bind failed");
        close(sockfd);
        return -1;
    }

    int network_count = 0;
    printf("Scanning for wireless networks...\n");
    
    while (network_count < max_networks) {
        ssize_t packet_length = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (packet_length < 0) {
            perror("Packet reception failed");
            break;
        }

        // Assuming the network information is in certain byte offsets, for simplicity
        int signal_strength = -100; // Placeholder for any signal strength logic
        if (buffer[0] == 0x08) { // Check for a beacon frame
            // Parse SSID and BSSID (dummy parsing for illustrative purposes)
            strncpy(networks[network_count].ssid, &buffer[10], SSID_LENGTH - 1); // Capture SSID
            snprintf(networks[network_count].bssid, sizeof(networks[network_count].bssid),
                     "%02x:%02x:%02x:%02x:%02x:%02x", buffer[6], buffer[7], buffer[8], buffer[9], buffer[10], buffer[11]);
            networks[network_count].signal_strength = signal_strength;

            // Increment the count of networks
            network_count++;
            printf("Found a network: %s\n", networks[network_count - 1].ssid);
        }
    }

    close(sockfd);
    return network_count;
}

int main() {
    // Prepare a list of networks
    const int max_networks = 50;
    WirelessNetwork networks[max_networks];

    // Call the scanning function
    int found_networks = scan_networks(networks, max_networks);
    
    // Print the discovered networks
    printf("\nTotal Networks Found: %d\n", found_networks);
    for (int i = 0; i < found_networks; i++) {
        print_network_info(&networks[i], i);
    }
    
    return 0;
}