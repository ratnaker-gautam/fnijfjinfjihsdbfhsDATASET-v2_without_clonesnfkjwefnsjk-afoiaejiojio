//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <string.h>
#include <time.h>

#define BUFSNAP 65536
#define MAX_PACKET 2048

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_packet_info(struct pcap_pkthdr header, const u_char *packet);
void log_packet(const char *filename, struct pcap_pkthdr header, const u_char *packet);

int main(int argc, char *argv[]) {
    char *dev, errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    
    // Check for device argument
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    dev = argv[1];

    // Open the capture interface
    handle = pcap_open_live(dev, BUFSNAP, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    printf("Listening on %s...\n", dev);
    
    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, (u_char *)handle);

    // Cleanup
    pcap_close(handle);
    return EXIT_SUCCESS;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet captured:\n");
    print_packet_info(*header, packet);
    
    // Log the packet to a file
    log_packet("captured_packets.log", *header, packet);
}

void print_packet_info(struct pcap_pkthdr header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14); // Skip Ethernet header
    time_t timestamp = header.ts.tv_sec;
    char time_buffer[26];
    struct tm* tm_info;

    tm_info = localtime(&timestamp);
    strftime(time_buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);

    printf("Timestamp: %s.%06ld\n", time_buffer, header.ts.tv_usec);
    printf("Packet length: %d bytes\n", header.len);
    printf("IP Source: %s\n", inet_ntoa(ip_header->ip_src));
    printf("IP Destination: %s\n", inet_ntoa(ip_header->ip_dst));

    // Example for UDP filter. Additional checks could be added here for TCP, ICMP, etc.
    if (ip_header->ip_p == IPPROTO_UDP) {
        struct udphdr *udp_header = (struct udphdr *)(packet + 14 + ip_header->ip_hl * 4);
        printf("UDP Source Port: %u\n", ntohs(udp_header->source));
        printf("UDP Destination Port: %u\n", ntohs(udp_header->dest));
    }
    printf("-------------------------------------------------\n");
}

void log_packet(const char *filename, struct pcap_pkthdr header, const u_char *packet) {
    FILE *log_file = fopen(filename, "a");
    if (log_file == NULL) {
        perror("Error opening log file");
        return;
    }

    fprintf(log_file, "Packet Length: %d bytes\n", header.len);
    fprintf(log_file, "Captured at: %ld.%06ld\n", header.ts.tv_sec, header.ts.tv_usec);
    
    // Log raw packet data
    for (int i = 0; i < header.len; ++i) {
        fprintf(log_file, "%02x ", packet[i]);
        if ((i + 1) % 16 == 0) {
            fprintf(log_file, "\n");
        }
    }
    fprintf(log_file, "\n\n");
    fclose(log_file);
}