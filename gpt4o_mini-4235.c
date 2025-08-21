//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>

#define SNAP_LEN 1518   // Max number of bytes to capture
#define SIZE_ETHERNET 14  // Ethernet header length
#define IP_HL(ip) (((ip)->ip_hl) & 0x0f)
#define IP_V(ip) (((ip)->ip_v) >> 4)

struct sniff_ethernet {
    u_char ether_dhost[6]; // Destination host address
    u_char ether_shost[6]; // Source host address
    u_short ether_type;     // Packet type
};

struct sniff_ip {
    u_char ip_vhl;           // Version & header length
    u_char ip_tos;           // Type of service
    u_short ip_len;          // Total length
    u_short ip_id;           // Identification
    u_short ip_off;          // Fragment offset field
    #define IP_RF 0x8000    // reserved fragment flag
    #define IP_MF 0x2000    // more fragments flag
    #define IP_OFFMASK 0x1fff // mask for fragmenting bits
    u_char ip_ttl;           // Time to live
    u_char ip_p;             // Protocol
    u_short ip_sum;          // Checksum
    struct in_addr ip_src, ip_dst; // Source and destination address
};

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct sniff_ethernet *ethernet;
    struct sniff_ip *ip;
    char src_ip[INET_ADDRSTRLEN], dst_ip[INET_ADDRSTRLEN];

    ethernet = (struct sniff_ethernet *)(packet);
    
    // Check if this is an IP packet (Ethernet type 0x0800)
    if (ntohs(ethernet->ether_type) == 0x0800) {
        ip = (struct sniff_ip *)(packet + SIZE_ETHERNET);

        // Convert src and dst IP addresses to string
        inet_ntop(AF_INET, &(ip->ip_src), src_ip, INET_ADDRSTRLEN);
        inet_ntop(AF_INET, &(ip->ip_dst), dst_ip, INET_ADDRSTRLEN);

        printf("Packet Captured:\n");
        printf("  From: %s\n", src_ip);
        printf("  To:   %s\n", dst_ip);
        printf("  Protocol: %d\n", ip->ip_p);
    }
}

int main(int argc, char *argv[]) {
    pcap_t *handle;               // Session handle
    char *dev;                    // Device to use for capturing
    char errbuf[PCAP_ERRBUF_SIZE]; // Error string
    struct bpf_program fp;        // Compiled filter program
    char filter_exp[] = "ip";     // Filter expression

    // Define the device to capture from, if not provided use the first found
    if (argc == 2) {
        dev = argv[1];
    } else {
        dev = pcap_lookupdev(errbuf);
        if (dev == NULL) {
            fprintf(stderr, "Device not found: %s\n", errbuf);
            return 2;
        }
    }

    // Open the device for capturing
    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2;
    }

    // Compile and apply the filter
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 2;
    }
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 2;
    }

    // Start capturing packets
    printf("Starting packet capture on device: %s\n", dev);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Clean up
    pcap_freecode(&fp);
    pcap_close(handle);

    return 0;
}