//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h> 
#include <netinet/tcp.h> 
#include <arpa/inet.h>
#include <math.h>
#include <string.h>

#define SNAP_LEN 1518
#define ETHERTYPE_IP 0x0800

// Function to calculate packets per second
void calculate_packets_per_second(int packet_count, double elapsed_time) {
    double pps = packet_count / elapsed_time;
    printf("Packets per Second: %.2f\n", pps);
}

// Function to get current time
double get_current_time() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec / 1000000.0;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    static int packet_count = 0;
    packet_count++;

    struct ip *ip_header = (struct ip *)(packet + 14); // Skip Ethernet header
    if (ip_header->ip_p == IPPROTO_TCP) {
        struct tcphdr *tcp_header = (struct tcphdr *)(packet + 14 + (ip_header->ip_hl * 4));
        printf("Packet #%d: Source IP: %s, Destination IP: %s\n",
               packet_count,
               inet_ntoa(ip_header->ip_src),
               inet_ntoa(ip_header->ip_dst));
    }

    // Calculate packets per second after every 10 packets
    if (packet_count % 10 == 0) {
        double elapsed_time = get_current_time() - *(double *)args;
        calculate_packets_per_second(packet_count, elapsed_time);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    char *dev = argv[1]; // Network device
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Get current time for initially calculating packets per second
    double start_time = get_current_time();

    // Open device for packet capture
    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Can't open device %s: %s\n", dev, errbuf);
        return 1;
    }

    // Start capturing packets
    printf("Starting packet capture on device: %s\n", dev);
    pcap_loop(handle, 0, packet_handler, (u_char *)&start_time);

    // Close the packet capture handle
    pcap_close(handle);
    printf("Packet capture finished.\n");
    return 0;
}