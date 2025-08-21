//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <arpa/inet.h>
#include <time.h>

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14);  // Assume Ethernet header is 14 bytes
    char source_ip[INET_ADDRSTRLEN], dest_ip[INET_ADDRSTRLEN];

    // Convert IP address to a readable format
    inet_ntop(AF_INET, &(ip_header->ip_src), source_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dest_ip, INET_ADDRSTRLEN);

    printf("\n--- Packet Encountered ---\n");
    printf("Timestamp: %s", ctime((const time_t *)&(header->ts.tv_sec)));
    printf("Source IP: %s\n", source_ip);
    printf("Destination IP: %s\n", dest_ip);
    printf("Total Length: %d bytes\n", ntohs(ip_header->ip_len));
    
    if (ip_header->ip_p == IPPROTO_UDP) {
        struct udphdr *udp_header = (struct udphdr *)(packet + 14 + ip_header->ip_hl * 4);
        printf("UDP Source Port: %d\n", ntohs(udp_header->uh_sport));
        printf("UDP Destination Port: %d\n", ntohs(udp_header->uh_dport));
    }

    printf("-------------------------\n");
}

void capture_packets(const char *dev) {
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];

    // Open the device for capturing
    handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return; 
    }

    printf("The Spirited Hunt Begins on device: %s\n", dev);
    pcap_loop(handle, 10, packet_handler, NULL); // Capture 10 packets

    // Cleanup
    pcap_close(handle);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE; 
    }

    char *dev = argv[1];
    capture_packets(dev);
    return EXIT_SUCCESS;
}