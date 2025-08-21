//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <netinet/ether.h>
#include <string.h>
#include <errno.h>

#define PROMISCUOUS 1
#define TIMEOUT 1000 // in milliseconds

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_packet_info(const u_char *packet, struct pcap_pkthdr header);

int main(int argc, char *argv[]) {
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];
    char *dev;
    struct bpf_program fp;
    char filter_exp[] = "ip"; // filter to capture only IP packets

    // Find a device to capture from
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Could not find a device: %s\n", errbuf);
        return 1;
    }

    // Open the network device for packet capture
    handle = pcap_open_live(dev, BUFSIZ, PROMISCUOUS, TIMEOUT, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 1;
    }

    // Compile and apply the filter
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 1;
    }
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 1;
    }

    printf("Listening on %s...\n", dev);
    pcap_loop(handle, 0, packet_handler, NULL); // Capture packets in a loop

    // Cleanup
    pcap_freecode(&fp);
    pcap_close(handle);
    return 0;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet_info(packet, *header);
}

void print_packet_info(const u_char *packet, struct pcap_pkthdr header) {
    struct ether_header *eth_header = (struct ether_header *) packet;
    const struct ip *ip_header;
    const struct tcphdr *tcp_header;
    const struct udphdr *udp_header;
    
    char src_mac[18], dst_mac[18];
    
    // Converting MAC addresses to readable format
    snprintf(src_mac, sizeof(src_mac), "%02x:%02x:%02x:%02x:%02x:%02x", 
             eth_header->ether_shost[0], eth_header->ether_shost[1], 
             eth_header->ether_shost[2], eth_header->ether_shost[3], 
             eth_header->ether_shost[4], eth_header->ether_shost[5]);
    snprintf(dst_mac, sizeof(dst_mac), "%02x:%02x:%02x:%02x:%02x:%02x", 
             eth_header->ether_dhost[0], eth_header->ether_dhost[1], 
             eth_header->ether_dhost[2], eth_header->ether_dhost[3], 
             eth_header->ether_dhost[4], eth_header->ether_dhost[5]);

    // Capture IP header
    ip_header = (struct ip *)(packet + sizeof(struct ether_header));
    uint16_t ip_len = ntohs(ip_header->ip_len);
    printf("Packet Length: %d Bytes\n", header.len);
    printf("Source MAC: %s\n", src_mac);
    printf("Destination MAC: %s\n", dst_mac);
    printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));
    
    if (ip_header->ip_p == IPPROTO_TCP) {
        tcp_header = (struct tcphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));
        printf("Protocol: TCP\n");
        printf("Source Port: %d\n", ntohs(tcp_header->source));
        printf("Destination Port: %d\n", ntohs(tcp_header->dest));
    } else if (ip_header->ip_p == IPPROTO_UDP) {
        udp_header = (struct udphdr *)(packet + sizeof(struct ether_header) + sizeof(struct ip));
        printf("Protocol: UDP\n");
        printf("Source Port: %d\n", ntohs(udp_header->source));
        printf("Destination Port: %d\n", ntohs(udp_header->dest));
    }

    printf("*****************************************************\n");
}