//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <string.h>

// Function to process captured packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14); // Ethernet header is 14 bytes
    
    printf("Yay! A packet has been captured! 🎉\n");
    printf("Packet size: %d bytes\n", header->len);
    printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));  
    printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));  

    // Determine the protocol type
    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            printf("Protocol: TCP 💌\n");
            break;
        case IPPROTO_UDP:
            printf("Protocol: UDP 📦\n");
            break;
        case IPPROTO_ICMP:
            printf("Protocol: ICMP 🐞\n");
            break;
        default:
            printf("Protocol: Other 🌍\n");
            break;
    }

    printf("----------------------------------------\n");
}

// Main function to set up the packet capturing
int main() {
    char *device;
    char errbuf[PCAP_ERRBUF_SIZE];
    
    // Find a device to capture packets from
    device = pcap_lookupdev(errbuf);
    if (device == NULL) {
        fprintf(stderr, "Couldn't find device: %s\n", errbuf);
        return 1;
    }

    printf("Sniffing packets on device: %s 🍭\n", device);

    // Open the device for packet capturing
    pcap_t *handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        return 2;
    }

    // Set the packet filter to capture only IP packets
    struct bpf_program fp;
    char filter_exp[] = "ip";
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not compile filter: %s\n", pcap_geterr(handle));
        return 2;
    }
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not set filter: %s\n", pcap_geterr(handle));
        return 2;
    }

    // Start capturing packets and send to packet_handler
    printf("Happy capturing packets! ⌨️🌈\n");
    pcap_loop(handle, 10, packet_handler, NULL);

    // Cleanup and close the pcap handle
    pcap_freecode(&fp);
    pcap_close(handle);
    printf("Goodbye! Happy monitoring! 👋💖\n");
    return 0;
}