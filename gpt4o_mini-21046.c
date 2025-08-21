//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: peaceful
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/ether.h>

#define MAX_BUFFER_SIZE 65536

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    // Pointer to the IP header
    struct ip *ip_header = (struct ip *)(packet + 14); // IP header starts after Ethernet header 
    char src_ip[INET_ADDRSTRLEN];
    char dst_ip[INET_ADDRSTRLEN];

    // Convert the IP address into a readable format
    inet_ntop(AF_INET, &(ip_header->ip_src), src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dst_ip, INET_ADDRSTRLEN);

    // Peaceful output of packet information
    printf("Captured a packet:\n");
    printf("Source IP: %s\n", src_ip);
    printf("Destination IP: %s\n", dst_ip);
    printf("Protocol: %d\n", ip_header->ip_p);
    printf("\n");
}

void start_monitoring(char *device) {
    char errbuf[PCAP_ERRBUF_SIZE];
    
    // Open the device for packet capturing
    pcap_t *handle = pcap_open_live(device, MAX_BUFFER_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        return;
    }

    printf("Listening on device: %s\n", device);
    
    // Start packet capture loop
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the pcap handle
    pcap_close(handle);
}

int main() {
    char *device;
    
    // Finding the first available network device
    device = pcap_lookupdev(NULL);
    if (device == NULL) {
        fprintf(stderr, "No devices found!\n");
        return 1;
    }

    // Start monitoring the selected device
    start_monitoring(device);

    return 0;
}