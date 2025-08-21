//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *buffer);

void capture_packets(pcap_t *handle) {
    if(handle == NULL) {
        fprintf(stderr, "Error in pcap_open_live\n");
        return;
    }
    pcap_loop(handle, 0, process_packet, NULL);
}

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *buffer) {
    struct ip *ip_header = (struct ip*)(buffer + 14); // Skip Ethernet header (14 bytes)
    struct tcphdr *tcp_header = (struct tcphdr*)(buffer + 14 + (ip_header->ip_hl * 4)); // Skip IP header

    char src_ip[INET_ADDRSTRLEN], dest_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(ip_header->ip_src), src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dest_ip, INET_ADDRSTRLEN);

    printf("Packet captured: \n");
    printf("Source IP: %s\n", src_ip);
    printf("Destination IP: %s\n", dest_ip);
    printf("Source Port: %d\n", ntohs(tcp_header->source));
    printf("Destination Port: %d\n", ntohs(tcp_header->dest));
    printf("-------------------------------------------------------------\n");
    
    // Recursive call to continue capturing packets
    // Note: we leverage pcap_loop for continual capturing, this just clarifies how recursion could be interpreted
    if (1) { // Condition to keep capturing, you can implement your exit logic
        capture_packets(args);
    }
}

int main(int argc, char *argv[]) {
    char *dev, errbuf[PCAP_ERRBUF_SIZE];

    // Find the first device for packets capturing
    dev = pcap_lookupdev(errbuf);
    if(dev == NULL) {
        fprintf(stderr, "Error finding device: %s\n", errbuf);
        return 1;
    }
    printf("Using device: %s\n", dev);

    // Open the device
    pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if(handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 1;
    }

    // Start capturing packets
    capture_packets(handle);

    // Close interface
    pcap_close(handle);
    return 0;
}