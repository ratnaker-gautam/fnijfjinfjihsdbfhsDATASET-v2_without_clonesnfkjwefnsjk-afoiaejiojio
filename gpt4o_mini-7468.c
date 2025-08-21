//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <netinet/ether.h>

#define SNAP_LEN 1518
#define SIZE_ETHERNET 14
#define BUF_SIZE 1024

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    const struct ether_header *eth_header;
    const struct ip *ip_header;
    const struct udphdr *udp_header;
    const struct tcphdr *tcp_header;
    char src_ip[INET_ADDRSTRLEN], dest_ip[INET_ADDRSTRLEN];
    u_int16_t ether_type;

    eth_header = (struct ether_header*) packet;
    ether_type = ntohs(eth_header->ether_type);

    if (ether_type == ETHERTYPE_IP) {
        ip_header = (struct ip*) (packet + SIZE_ETHERNET);
        inet_ntop(AF_INET, &ip_header->ip_src, src_ip, sizeof(src_ip));
        inet_ntop(AF_INET, &ip_header->ip_dst, dest_ip, sizeof(dest_ip));

        printf("Source IP: %s\n", src_ip);
        printf("Destination IP: %s\n", dest_ip);

        // Proceed with transport-layer protocol analysis
        if (ip_header->ip_p == IPPROTO_UDP) {
            udp_header = (struct udphdr*) (packet + SIZE_ETHERNET + sizeof(struct ip));
            printf("Protocol: UDP\n");
            printf("Source Port: %d\n", ntohs(udp_header->source));
            printf("Destination Port: %d\n", ntohs(udp_header->dest));
        } else if (ip_header->ip_p == IPPROTO_TCP) {
            tcp_header = (struct tcphdr*) (packet + SIZE_ETHERNET + sizeof(struct ip));
            printf("Protocol: TCP\n");
            printf("Source Port: %d\n", ntohs(tcp_header->source));
            printf("Destination Port: %d\n", ntohs(tcp_header->dest));
            // Check TCP flags
            printf("Flags: ");
            if (tcp_header->fin) printf("FIN ");
            if (tcp_header->syn) printf("SYN ");
            if (tcp_header->rst) printf("RST ");
            if (tcp_header->psh) printf("PSH ");
            if (tcp_header->ack) printf("ACK ");
            if (tcp_header->urg) printf("URG ");
            printf("\n");
        } else {
            printf("Other Protocol: %d\n", ip_header->ip_p);
        }
    } else {
        printf("Not an IP packet\n");
    }
    printf("-----------------------------------\n");
}

void print_usage() {
    printf("Usage: ./packet_monitor <interface>\n");
}

int main(int argc, char *argv[]) {
    char *dev, errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    if (argc != 2) {
        print_usage();
        return 1;
    }

    dev = argv[1];

    // Open the device for packet capture
    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 2;
    }

    // Set the filter for capturing only IP packets
    struct bpf_program fp;
    char filter_exp[] = "ip";
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 2;
    }
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 2;
    }

    // Start the packet capture loop
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_freecode(&fp);
    pcap_close(handle);
    
    return 0;
}