//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct iphdr *ip_header = (struct iphdr *)(packet + 14); // IP header starts after Ethernet header
    char source_ip[INET_ADDRSTRLEN];
    char dest_ip[INET_ADDRSTRLEN];

    inet_ntop(AF_INET, &ip_header->saddr, source_ip, sizeof(source_ip));
    inet_ntop(AF_INET, &ip_header->daddr, dest_ip, sizeof(dest_ip));

    printf("🌹 A new packet has arrived! 🌹\n");
    printf("From: %s  ❤️ To: %s\n", source_ip, dest_ip);
    printf("Packet length: %d bytes\n\n", header->len);
}

int main(int argc, char *argv[]) {
    char *dev, errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1; 
    }

    dev = argv[1];

    // Open the device for packet capture
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2; 
    }

    // Just a little introduction to the romantic endeavor we embark upon
    printf("💌 Welcome to the world of packet watching, full of passion and data! 💌\n");
    printf("Listening for sweet whispers across the network on %s...\n\n", dev);

    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the handle
    pcap_close(handle);
    return 0;
}