//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <string.h>

#define MAXBYTES2CAPTURE 2048

// Packet processing function
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_hdr = (struct ip *)(packet + 14); // Ethernet header is 14 bytes
    struct tcphdr *tcp_hdr;
    struct udphdr *udp_hdr;
    
    // Extracting IP address
    char src_ip[INET_ADDRSTRLEN];
    char dest_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(ip_hdr->ip_src), src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_hdr->ip_dst), dest_ip, INET_ADDRSTRLEN);

    // Printing header information
    printf("Packet captured:\n");
    printf("Received packet size: %d bytes\n", header->len);
    printf("Source IP: %s\n", src_ip);
    printf("Destination IP: %s\n", dest_ip);
    printf("Protocol: %d\n", ip_hdr->ip_p);
    
    // Check for TCP
    if (ip_hdr->ip_p == IPPROTO_TCP) {
        tcp_hdr = (struct tcphdr *)(packet + 14 + (ip_hdr->ip_hl * 4));
        printf("TCP Source Port: %d\n", ntohs(tcp_hdr->source));
        printf("TCP Destination Port: %d\n", ntohs(tcp_hdr->dest));
    }
    
    // Check for UDP
    else if (ip_hdr->ip_p == IPPROTO_UDP) {
        udp_hdr = (struct udphdr *)(packet + 14 + (ip_hdr->ip_hl * 4));
        printf("UDP Source Port: %d\n", ntohs(udp_hdr->source));
        printf("UDP Destination Port: %d\n", ntohs(udp_hdr->dest));
    }
    
    printf("---------------------------------------------------------\n");
}

int main(int argc, char *argv[]) {
    char *dev; // Device to sniff
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle; // Session handle
    struct bpf_program fp; // Compiled filter program
    char filter_exp[] = "ip"; // Filter expression
    bpf_u_int32 net; // Network number

    /* Step 1: Find the default device */
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Could not find default device: %s\n", errbuf);
        return 1;
    }
    printf("Using device %s\n", dev);

    /* Step 2: Open the device for capturing */
    handle = pcap_open_live(dev, MAXBYTES2CAPTURE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 1;
    }
    
    /* Step 3: Compile the filter expression */
    if (pcap_compile(handle, &fp, filter_exp, 0, net) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 1;
    }

    /* Step 4: Set the compiled filter */
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 1;
    }

    /* Step 5: Start capturing packets */
    printf("Starting packet capture... Press Ctrl+C to stop.\n");
    pcap_loop(handle, 0, packet_handler, NULL);

    /* Step 6: Cleanup */
    pcap_freecode(&fp);
    pcap_close(handle);

    return 0;
}