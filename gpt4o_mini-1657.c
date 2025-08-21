//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>

// The foggy streets of London shrouded the mystery of the night,
// As I, Sherlock Holmes, took a keen interest in the unseen threads of communication.
// A curious packet sniffer designed to unveil the world of packets danced within my mind.

#define DEFAULT_SNAPLEN 65535
#define DEFAULT_PROMISCUOUS 1
#define DEFAULT_TIMEOUT 1000

// A grand function to capture packets and unveil their secrets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ether_header {
        u_char  ether_dhost[6]; /* destination ether address */
        u_char  ether_shost[6]; /* source ether address    */
        u_short ether_type;      /* packet type ID field    */
    };

    const struct ether_header *eth_header = (struct ether_header *)packet;

    // Extract source and destination addresses from the ether header
    char src_mac[18], dst_mac[18];
    snprintf(src_mac, sizeof(src_mac), "%02x:%02x:%02x:%02x:%02x:%02x",
             eth_header->ether_shost[0], eth_header->ether_shost[1],
             eth_header->ether_shost[2], eth_header->ether_shost[3],
             eth_header->ether_shost[4], eth_header->ether_shost[5]);
    snprintf(dst_mac, sizeof(dst_mac), "%02x:%02x:%02x:%02x:%02x:%02x",
             eth_header->ether_dhost[0], eth_header->ether_dhost[1],
             eth_header->ether_dhost[2], eth_header->ether_dhost[3],
             eth_header->ether_dhost[4], eth_header->ether_dhost[5]);

    // The type of packet we are dealing with
    u_int16_t eth_type = ntohs(eth_header->ether_type);
    
    // Discovering the nature of the packet
    switch(eth_type) {
        case 0x0800: // IPv4
            printf("Captured an IPv4 packet:\n");
            printf(" Source MAC: %s\n Destination MAC: %s\n", src_mac, dst_mac);
            break;
        case 0x0806: // ARP
            printf("Captured an ARP packet:\n");
            printf(" Source MAC: %s\n Destination MAC: %s\n", src_mac, dst_mac);
            break;
        default: // Other
            printf("Captured an unknown packet:\n");
            printf(" Source MAC: %s\n Destination MAC: %s\n", src_mac, dst_mac);
            break;
    }
}

// The function where the packet sniffer begins its journey
void start_sniffing(const char* dev) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the device for packet capture
    handle = pcap_open_live(dev, DEFAULT_SNAPLEN, DEFAULT_PROMISCUOUS, DEFAULT_TIMEOUT, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        exit(EXIT_FAILURE);
    }

    // Set the packet filter to capture only the desired packets if necessary
    // pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN);
    // pcap_setfilter(handle, &fp);

    printf("Packet capturing on device: %s...\n", dev);
    
    // Start the packet capturing process
    pcap_loop(handle, 0, packet_handler, NULL);
    
    // Close the handler after capturing is stopped
    pcap_close(handle);
}

int main(int argc, char **argv) {
    char *dev; // Device to capture packets on

    // With a twinkle in my eye, I ventured to ascertain the available devices
    dev = pcap_lookupdev(argv[1]);
    
    if (dev == NULL) {
        fprintf(stderr, "Couldn't find a suitable device: %s\n", pcap_geterr(dev));
        return EXIT_FAILURE;
    }

    printf("Device found: %s\n", dev);
    // Commence capturing packets, delving into the depths of networking
    start_sniffing(dev);

    return EXIT_SUCCESS;
}