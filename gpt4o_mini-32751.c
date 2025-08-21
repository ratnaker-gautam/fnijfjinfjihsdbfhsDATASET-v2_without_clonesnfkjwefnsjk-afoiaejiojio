//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <ifaddrs.h>
#include <sys/types.h>
#include <linux/if_ether.h>
#include <net/ethernet.h>
#include <pcap.h>

#define BUFSIZE 1024
#define ETHERNET_HEADER_SIZE 14

// Structure to hold information about found networks
typedef struct {
    char ssid[32];
    char bssid[18];
    int signal_strength;
} Network;

Network networks[100]; // An array to store found networks
int net_count = 0;

// Callback function for pcap loop
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    if (net_count >= 100) return; // Prevent overflow

    struct ether_header *eth_header = (struct ether_header *) packet;
    // Check if the packet is an 802.11 packet
    if (ntohs(eth_header->ether_type) == ETHERTYPE_PUP || ntohs(eth_header->ether_type) == ETHERTYPE_IP) {
        return;
    }

    // Extract BSSID (source MAC address)
    snprintf(networks[net_count].bssid, sizeof(networks[net_count].bssid), 
             "%02x:%02x:%02x:%02x:%02x:%02x", 
             eth_header->ether_shost[0],
             eth_header->ether_shost[1],
             eth_header->ether_shost[2],
             eth_header->ether_shost[3],
             eth_header->ether_shost[4],
             eth_header->ether_shost[5]);

    // Extract SSID if present (simplified example)
    int signal_strength = (int)(packet[27] - 256); // 27 is the typical location of SSID signal strength
    networks[net_count].signal_strength = signal_strength;

    // Placeholder for SSID extraction
    snprintf(networks[net_count].ssid, sizeof(networks[net_count].ssid), "Network%d", net_count + 1);

    net_count++;
}

void print_networks() {
    printf("Found Networks:\n");
    printf("SSID\t\t\tBSSID\t\t\tSignal Strength\n");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < net_count; i++) {
        printf("%-20s %-20s %d dBm\n", networks[i].ssid, networks[i].bssid, networks[i].signal_strength);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *interface = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the capture handle
    handle = pcap_open_live(interface, BUFSIZE, 1, 100, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", interface, errbuf);
        return EXIT_FAILURE;
    }

    // Start the packet loop
    pcap_loop(handle, 0, packet_handler, NULL);

    // Print found networks
    print_networks();

    // Clean up
    pcap_close(handle);
    return EXIT_SUCCESS;
}