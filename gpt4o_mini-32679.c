//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <string.h>
#include <time.h>

#define MAX_PACKETS 1000

typedef struct {
    int tcp_count;
    int udp_count;
    int other_count;
} PacketStats;

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    PacketStats *stats = (PacketStats *)args;
    
    // Pointer to the IP header
    struct ip *ip_header = (struct ip *)(packet + 14); // Skip Ethernet header (14 bytes)
    
    // Basic logging
    char src_ip[INET_ADDRSTRLEN];
    char dest_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(ip_header->ip_src), src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dest_ip, INET_ADDRSTRLEN);
    
    // Determine protocol type
    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            stats->tcp_count++;
            printf("TCP Packet: Src: %s, Dst: %s\n", src_ip, dest_ip);
            break;
        case IPPROTO_UDP:
            stats->udp_count++;
            printf("UDP Packet: Src: %s, Dst: %s\n", src_ip, dest_ip);
            break;
        default:
            stats->other_count++;
            printf("Other Packet: Src: %s, Dst: %s, Proto: %d\n", src_ip, dest_ip, ip_header->ip_p);
            break;
    }
}

void print_statistics(PacketStats *stats) {
    printf("\nPacket Capture Statistics:\n");
    printf("Total TCP Packets: %d\n", stats->tcp_count);
    printf("Total UDP Packets: %d\n", stats->udp_count);
    printf("Total Other Protocols: %d\n", stats->other_count);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <network_interface>\n", argv[0]);
        return 1;
    }

    char *dev = argv[1]; // Network device
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the device for capturing
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2;
    }

    PacketStats stats = {0, 0, 0}; // Initialize stats

    // Setup a callback function to handle packets
    if (pcap_loop(handle, MAX_PACKETS, packet_handler, (u_char *)&stats) < 0) {
        fprintf(stderr, "Error during pcap_loop(): %s\n", pcap_geterr(handle));
        return 3;
    }

    // Close the device
    pcap_close(handle);

    // Print final statistics
    print_statistics(&stats);

    return 0;
}