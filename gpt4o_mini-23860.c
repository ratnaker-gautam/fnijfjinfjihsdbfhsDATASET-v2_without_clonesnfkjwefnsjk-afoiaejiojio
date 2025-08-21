//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/ether.h>
#include <string.h>

// Function to print packets in a colorful style
void print_color(const char *text, const char *color) {
    printf("%s%s\033[0m", color, text);
}

// Callback function to process captured packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ethhdr *eth = (struct ethhdr *)packet;
    struct iphdr *ip;
    
    // Print Ethernet Header
    print_color("Ethernet Header:\n", "\033[1;36m");
    printf("  Source MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
           eth->h_source[0], eth->h_source[1],
           eth->h_source[2], eth->h_source[3],
           eth->h_source[4], eth->h_source[5]);

    printf("  Dest MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
           eth->h_dest[0], eth->h_dest[1],
           eth->h_dest[2], eth->h_dest[3],
           eth->h_dest[4], eth->h_dest[5]);

    // Check for IP packets
    if (ntohs(eth->h_proto) == ETH_P_IP) {
        ip = (struct iphdr *)(packet + sizeof(struct ethhdr));
        
        // Print IP Header
        print_color("IP Header:\n", "\033[1;32m");
        printf("  Source IP: %s\n", inet_ntoa(*(struct in_addr *)&ip->saddr));
        printf("  Dest IP: %s\n", inet_ntoa(*(struct in_addr *)&ip->daddr));
        printf("  Protocol: %d\n", (unsigned int)ip->protocol);
        
        // To demonstrate multi-protocol support
        switch (ip->protocol) {
            case 1:  // ICMP
                print_color("  Protocol Type: ICMP\n", "\033[1;34m");
                break;
            case 6:  // TCP
                print_color("  Protocol Type: TCP\n", "\033[1;35m");
                break;
            case 17: // UDP
                print_color("  Protocol Type: UDP\n", "\033[1;33m");
                break;
            default:
                print_color("  Protocol Type: Unknown\n", "\033[1;31m");
                break;
        }
        
        print_color("--------------------------------------------------\n", "\033[0m");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the device for capturing packets
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2;
    }

    // Set a filter for capturing only IP packets
    struct bpf_program fp;
    if (pcap_compile(handle, &fp, "ip", 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not compile filter: %s\n", pcap_geterr(handle));
        return 2;
    }
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not set filter: %s\n", pcap_geterr(handle));
        return 2;
    }

    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Clean up
    pcap_freecode(&fp);
    pcap_close(handle);
    return 0;
}