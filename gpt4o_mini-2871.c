//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: shocked
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define SNAP_LEN 1518  // Max bytes captured per packet
#define SIZE_ETHERNET 14  // Ethernet header length

// Ethernet header structure
struct ethernet_header {
    u_char dest_mac[6];    // Destination MAC
    u_char src_mac[6];     // Source MAC
    u_short eth_type;       // Ethernet type
};

// Function to capture packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ethernet_header *eth_header = (struct ethernet_header *) packet;

    // Print the captured packet details
    printf("Packet captured!\n");
    printf("Length: %d bytes\n", header->len);
    printf("Ethernet Header:\n");
    printf("\tSource MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
           eth_header->src_mac[0], eth_header->src_mac[1],
           eth_header->src_mac[2], eth_header->src_mac[3],
           eth_header->src_mac[4], eth_header->src_mac[5]);
    printf("\tDestination MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
           eth_header->dest_mac[0], eth_header->dest_mac[1],
           eth_header->dest_mac[2], eth_header->dest_mac[3],
           eth_header->dest_mac[4], eth_header->dest_mac[5]);
    
    printf("\tEthernet Type: 0x%04x\n", ntohs(eth_header->eth_type));
    printf("--------------------------------------------------\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *dev = argv[1];  // Device to capture on
    char errbuf[PCAP_ERRBUF_SIZE];

    // Open the capture device for reading
    pcap_t *handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Setup filter for capturing only IP packets
    struct bpf_program fp;
    char filter_exp[] = "ip";
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }
  
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Start the packet capturing loop
    printf("Capturing packets on %s...\n", dev);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_freecode(&fp);
    pcap_close(handle);
    
    return EXIT_SUCCESS;
}