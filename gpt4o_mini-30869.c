//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <string.h>

#define SNAP_LEN 65535

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    struct udphdr *udp_header;
    struct tcphdr *tcp_header;

    // Get the IP header from the Ethernet frame
    ip_header = (struct ip *)(packet + 14);

    // Print timestamp
    printf("Timestamp: %ld.%06ld\n", header->ts.tv_sec, header->ts.tv_usec);
    
    // Print IP addresses
    char src_ip[INET_ADDRSTRLEN];
    char dst_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(ip_header->ip_src), src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dst_ip, INET_ADDRSTRLEN);
    
    printf("Source IP: %s\n", src_ip);
    printf("Destination IP: %s\n", dst_ip);
    
    // Print protocol
    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            tcp_header = (struct tcphdr *)(packet + 14 + (ip_header->ip_hl * 4));
            printf("Protocol: TCP\n");
            printf("Source Port: %d, Destination Port: %d\n", ntohs(tcp_header->source), ntohs(tcp_header->dest));
            break;
            
        case IPPROTO_UDP:
            udp_header = (struct udphdr *)(packet + 14 + (ip_header->ip_hl * 4));
            printf("Protocol: UDP\n");
            printf("Source Port: %d, Destination Port: %d\n", ntohs(udp_header->source), ntohs(udp_header->dest));
            break;
            
        default:
            printf("Protocol: Other (%d)\n", ip_header->ip_p);
            break;
    }
    
    printf("\n");
}

int main(int argc, char *argv[]) {
    pcap_t *handle;                  
    char *dev;                      
    char errbuf[PCAP_ERRBUF_SIZE];  
    struct bpf_program fp;          
    char filter_exp[] = "ip";        

    // Find a suitable device
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Could not find a device: %s\n", errbuf);
        return 1;
    }
    
    // Open the device for capturing
    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2;
    }

    // Compile the filter expression
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 2;
    }

    // Set the filter
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter: %s\n", pcap_geterr(handle));
        return 2;
    }

    // Capture packets
    printf("Listening on %s...\n", dev);
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_freecode(&fp);
    pcap_close(handle);
    
    return 0;
}