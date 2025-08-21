//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ether.h>
#include <ifaddrs.h>
#include <signal.h>

#define SNAP_LEN 1518  // max number of bytes to capture
#define CHANNEL 6
#define PROMISCUOUS_MODE 1

volatile sig_atomic_t stop;

void intHandler(int dummy) {
    stop = 1;
}

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ether_header *eptr;  // ethernet header
    unsigned char *ptr;

    eptr = (struct ether_header *)(packet);
    if (ntohs(eptr->ether_type) == ETHERTYPE_IP) {  // check for IP packet
        return;
    }
    
    // Assuming we're capturing probe requests for wireless networks
    ptr = (unsigned char *)(packet + sizeof(struct ether_header));
    
    // Process the packet here (extract SSID and MAC Address)
    char ssid[33] = {0};  // Assuming SSID max length = 32 + 1 for null terminator
    int ssid_len = packet[56];  // Assuming SSID is at a specific location within the frame

    if (ssid_len > 0 && ssid_len < 32) {
        memcpy(ssid, &packet[57], ssid_len);
    }

    printf("Found SSID: %s, MAC: %s\n", ssid, ether_ntoa((struct ether_addr *)eptr->ether_shost));
}

int main(int argc, char *argv[]) {
    char *dev;                       // device to sniff on
    char errbuf[PCAP_ERRBUF_SIZE];  // error buffer
    pcap_t *handle;                 // packet capture handle

    // Signal handling for graceful termination
    signal(SIGINT, intHandler);
    
    // Find a suitable device
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Device lookup failed: %s\n", errbuf);
        return EXIT_FAILURE;
    }
    printf("Using device: %s\n", dev);

    // Open the device for capturing
    handle = pcap_open_live(dev, SNAP_LEN, PROMISCUOUS_MODE, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Set the filter for only capturing WiFi probe requests and beacons
    struct bpf_program fp;
    char filter_exp[] = "type mgt subtype probe-req || type mgt subtype beacon";
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Start the capture loop
    printf("Starting packet capture... Press Ctrl+C to stop.\n");
    pcap_loop(handle, 0, process_packet, NULL);

    // Cleanup
    pcap_freecode(&fp);
    pcap_close(handle);
    printf("\nCapture finished. Exiting...\n");

    return EXIT_SUCCESS;
}