//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ether.h>
#include <unistd.h>

#define SNAP_LEN 1518

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ether_header *eth_header;
    eth_header = (struct ether_header *) packet;

    // Checking if packet is an Ethernet frame
    if (ntohs(eth_header->ether_type) == ETHERTYPE_IP) {
        char src_mac[18], dest_mac[18];
        sprintf(src_mac, "%02X:%02X:%02X:%02X:%02X:%02X",
                eth_header->ether_shost[0],
                eth_header->ether_shost[1],
                eth_header->ether_shost[2],
                eth_header->ether_shost[3],
                eth_header->ether_shost[4],
                eth_header->ether_shost[5]);
        
        sprintf(dest_mac, "%02X:%02X:%02X:%02X:%02X:%02X",
                eth_header->ether_dhost[0],
                eth_header->ether_dhost[1],
                eth_header->ether_dhost[2],
                eth_header->ether_dhost[3],
                eth_header->ether_dhost[4],
                eth_header->ether_dhost[5]);

        printf("Source MAC: %s, Destination MAC: %s\n", src_mac, dest_mac);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *dev = argv[1]; // the network interface to scan
    char errbuf[PCAP_ERRBUF_SIZE];

    // Open the capture device
    pcap_t *handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Start packet capture
    printf("Starting network scan on interface %s...\n", dev);
    pcap_loop(handle, 10, packet_handler, NULL); // Capture 10 packets

    // Close the session
    pcap_close(handle);
    printf("Network scan completed.\n");
    
    return EXIT_SUCCESS;
}