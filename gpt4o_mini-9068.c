//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <string.h>

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet captured! It's like finding a rare Pokémon! 🎉\n");

    // Let's do some fun stuff with the packet
    const struct ethernet_hdr {
        u_char  dst[6];
        u_char  src[6];
        u_short type;
    } *eth_hdr;

    eth_hdr = (struct ethernet_hdr *)packet;

    printf("Source MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
           eth_hdr->src[0], eth_hdr->src[1], eth_hdr->src[2],
           eth_hdr->src[3], eth_hdr->src[4], eth_hdr->src[5]);

    printf("Destination MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
           eth_hdr->dst[0], eth_hdr->dst[1], eth_hdr->dst[2],
           eth_hdr->dst[3], eth_hdr->dst[4], eth_hdr->dst[5]);

    printf("EtherType: 0x%04x\n\n", ntohs(eth_hdr->type));

    // Let’s confuse the user a bit with some packet stats
    printf("Did you know? This packet is %lu bytes long! That's more than a sandwich!\n", header->len);
    printf("Captured at timestamp: %ld.%06ld seconds. Have a time machine ready! 🕰️\n",
           header->ts.tv_sec, header->ts.tv_usec);

    // So much fun, but we can't keep everything!
    printf("---------------\n");
}

int main(int argc, char *argv[]) {
    char *dev;               // The device to capture from
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer for pcap calls
    pcap_t *handle;         // The pcap descriptor

    // Looking for a device
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Couldn't find a device: %s\n", errbuf);
        return 1;
    }

    printf("Using device: %s. Get ready to capture packets like a pro!\n", dev);

    // Open the device for live capture
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Couldn't open device %s: %s\n", dev, errbuf);
        return 2;
    }

    // Let's wear our detective hats! 🕵️
    printf("Starting the packet capture! Get your magnifying glasses out! 🔍\n");

    // Start capturing packets
    pcap_loop(handle, 10, packet_handler, NULL); // Capturing 10 packets; but you can catch more!

    // Time to put our fancy cape away
    pcap_close(handle); // Closing the pcap handle
    printf("Closed the packet capture. Go get some snacks! 🍕\n");

    return 0;
}