//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netinet/ip6.h>
#include <arpa/inet.h>
#include <string.h>

#define MAX_PACKETS 1000

// Global statistics
static int totalPackets = 0;
static int tcpPackets = 0;
static int udpPackets = 0;
static int icmpPackets = 0;

// Callback function for packet capture
void packetHandler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    totalPackets++;

    struct ip *ipHeader = (struct ip*)(packet + 14); // Ethernet header is 14 bytes
    if(ipHeader->ip_v == 4) { // IPv4
        switch (ipHeader->ip_p) {
            case IPPROTO_TCP:
                tcpPackets++;
                break;
            case IPPROTO_UDP:
                udpPackets++;
                break;
            case IPPROTO_ICMP:
                icmpPackets++;
                break;
            default:
                break;
        }
    }
}

// Print statistics
void printStatistics() {
    printf("\n--- Packet Capture Statistics ---\n");
    printf("Total Packets: %d\n", totalPackets);
    printf("TCP Packets: %d\n", tcpPackets);
    printf("UDP Packets: %d\n", udpPackets);
    printf("ICMP Packets: %d\n", icmpPackets);
    printf("---------------------------------\n");
}

int main(int argc, char *argv[]) {
    char *dev;                // Device name
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle;          // Packet capture handle

    // Check for device
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Could not find suitable device: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    // Open device for packet capture
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    printf("Monitoring packets on device: %s\n", dev);

    // Capture packets
    pcap_loop(handle, MAX_PACKETS, packetHandler, NULL);

    // Print final statistics
    printStatistics();

    // Close the capture handle
    pcap_close(handle);
    return EXIT_SUCCESS;
}