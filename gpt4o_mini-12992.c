//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>

#define SIZE_ETHERNET 14
#define BUFFER_SIZE 65536

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_ip_header(const struct ip *iph);
void print_tcp_header(const struct tcphdr *tcph);
void print_udp_header(const struct udphdr *udph);
void print_payload(const u_char *payload, int len);

int main(int argc, char *argv[]) {
    pcap_t *handle; // packet capture handle
    char *dev;      // device to sniff on
    char errbuf[PCAP_ERRBUF_SIZE]; // error buffer
    struct bpf_program fp; // compiled filter
    char filter_exp[] = "ip"; // filter expression
    bpf_u_int32 net; // IP of the device

    // Check for device name
    if(argc < 2) {
        fprintf(stderr, "Usage: %s <device>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the device for packet capture
    dev = argv[1];
    handle = pcap_open_live(dev, BUFFER_SIZE, 1, 1000, errbuf);

    // Check if the handle is valid
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Compile and set the filter
    if (pcap_compile(handle, &fp, filter_exp, 0, net) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }
    
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Capture packets in a loop
    pcap_loop(handle, 0, process_packet, NULL);

    // Close the pcap handle and free memory
    pcap_freecode(&fp);
    pcap_close(handle);
    return EXIT_SUCCESS;
}

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *iph = (struct ip *)(packet + SIZE_ETHERNET);
    struct tcphdr *tcph = (struct tcphdr *)(packet + SIZE_ETHERNET + sizeof(struct ip));
    struct udphdr *udph = (struct udphdr *)(packet + SIZE_ETHERNET + sizeof(struct ip));

    printf("Packet captured at %s", ctime((const time_t *)&header->ts.tv_sec));
    printf("Packet length: %d\n", header->len);
    
    // Print IP header
    printf("---- IP Header ----\n");
    print_ip_header(iph);

    // Determine if TCP or UDP
    if (iph->ip_p == IPPROTO_TCP) {
        printf("---- TCP Header ----\n");
        print_tcp_header(tcph);
        print_payload((u_char *)(packet + SIZE_ETHERNET + sizeof(struct ip) + sizeof(struct tcphdr)), header->len - (SIZE_ETHERNET + sizeof(struct ip) + sizeof(struct tcphdr)));
    } else if (iph->ip_p == IPPROTO_UDP) {
        printf("---- UDP Header ----\n");
        print_udp_header(udph);
        print_payload((u_char *)(packet + SIZE_ETHERNET + sizeof(struct ip) + sizeof(struct udphdr)), header->len - (SIZE_ETHERNET + sizeof(struct ip) + sizeof(struct udphdr)));
    } else {
        printf("Unsupported protocol: %d\n", iph->ip_p);
    }

    printf("\n");
}

void print_ip_header(const struct ip *iph) {
    printf("Source IP: %s\n", inet_ntoa(iph->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(iph->ip_dst));
    printf("IP Version: %u\n", iph->ip_v);
    printf("IP Header Length: %u bytes\n", iph->ip_hl*4);
    printf("Total Length: %u bytes\n", ntohs(iph->ip_len));
    printf("TTL: %u\n", iph->ip_ttl);
    printf("Protocol: %u\n", iph->ip_p);
}

void print_tcp_header(const struct tcphdr *tcph) {
    printf("Source Port: %u\n", ntohs(tcph->source));
    printf("Destination Port: %u\n", ntohs(tcph->dest));
    printf("Sequence Number: %u\n", ntohl(tcph->seq));
    printf("Acknowledgment Number: %u\n", ntohl(tcph->ack_seq));
    printf("TCP Header Length: %u bytes\n", tcph->doff*4);
    printf("Flags: U:%u A:%u P:%u R:%u S:%u F:%u\n", 
        (tcph->urg) ? 1 : 0, (tcph->ack) ? 1 : 0, 
        (tcph->psh) ? 1 : 0, (tcph->rst) ? 1 : 0, 
        (tcph->syn) ? 1 : 0, (tcph->fin) ? 1 : 0);
}

void print_udp_header(const struct udphdr *udph) {
    printf("Source Port: %u\n", ntohs(udph->source));
    printf("Destination Port: %u\n", ntohs(udph->dest));
    printf("Length: %u bytes\n", ntohs(udph->len));
}

void print_payload(const u_char *payload, int len) {
    printf("---- Payload ----\n");
    for(int i = 0; i < len; i++) {
        if(i % 16 == 0) printf("\n");
        printf("%02X ", payload[i]);
    }
    printf("\n");
}