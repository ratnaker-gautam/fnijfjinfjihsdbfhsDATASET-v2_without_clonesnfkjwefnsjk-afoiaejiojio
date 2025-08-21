//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <string.h>

// Unveil the potion to decode the network secrets
void unravel_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    const struct ip *ip_header = (struct ip *)(packet + 14); // Skip the Ethernet header
    char src_ip[INET_ADDRSTRLEN];
    char dst_ip[INET_ADDRSTRLEN];

    // Cast the IP addresses into decipherable strings
    inet_ntop(AF_INET, &ip_header->ip_src, src_ip, sizeof(src_ip));
    inet_ntop(AF_INET, &ip_header->ip_dst, dst_ip, sizeof(dst_ip));

    printf("Captured Packet:\n");
    printf("From: %s\n", src_ip);
    printf("To: %s\n", dst_ip);
    printf("Protocol: %d\n", ip_header->ip_p);
    printf("Total Length: %d bytes\n", ntohs(ip_header->ip_len));
    printf("-----------------------------\n");
}

// The scroll reveals speaking secrets of the packets
void potion_brew(const char *device) {
    char error_buffer[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // The net, a mere illusion called open
    handle = pcap_open_live(device, BUFSIZ, 1, 1000, error_buffer);
    if (handle == NULL) {
        fprintf(stderr, "Cannot open device %s: %s\n", device, error_buffer);
        exit(EXIT_FAILURE);
    }

    // Enchant the capture spell and await the incoming spirits
    pcap_loop(handle, 0, unravel_packet, NULL);

    // Parting spell, to release the spirits
    pcap_close(handle);
}

int main(int argc, char *argv[]) {
    // The starry night of arguments
    if (argc != 2) {
        printf("A lone traveler seeks the path: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    const char *device = argv[1];

    // Begin the mystical journey upon the packets
    printf("The mystical incantation begins on device: %s\n", device);
    potion_brew(device);
    
    return EXIT_SUCCESS;
}