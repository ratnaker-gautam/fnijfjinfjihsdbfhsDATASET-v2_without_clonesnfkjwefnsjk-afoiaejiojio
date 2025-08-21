//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *) (packet + 14);
    int ip_header_length = ip_header->ip_hl * 4;
    struct tcphdr *tcp_header = (struct tcphdr *) (packet + 14 + ip_header_length);
    struct udphdr *udp_header = (struct udphdr *) (packet + 14 + ip_header_length);

    switch (ip_header->ip_p) {
        case IPPROTO_TCP:
            printf("TCP packet\n");
            printf("Source port: %d\n", ntohs(tcp_header->source));
            printf("Destination port: %d\n", ntohs(tcp_header->dest));
            break;
        case IPPROTO_UDP:
            printf("UDP packet\n");
            printf("Source port: %d\n", ntohs(udp_header->source));
            printf("Destination port: %d\n", ntohs(udp_header->dest));
            break;
        default:
            printf("Unknown protocol\n");
            break;
    }
    printf("\n");
}

int main() {
    char *device;
    pcap_t *handle;
    char error_buffer[PCAP_ERRBUF_SIZE];
    struct bpf_program filter;
    char filter_string[] = "tcp and port 80";
    int optimize = 1;

    device = pcap_lookupdev(error_buffer);
    if (device == NULL) {
        fprintf(stderr, "Error finding a suitable device: %s\n", error_buffer);
        return EXIT_FAILURE;
    }

    handle = pcap_open_live(device, BUFSIZ, 1, 1000, error_buffer);
    if (handle == NULL) {
        fprintf(stderr, "Error opening the device: %s\n", error_buffer);
        return EXIT_FAILURE;
    }

    if (pcap_compile(handle, &filter, filter_string, optimize, 0) == -1) {
        fprintf(stderr, "Error compiling the filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "Error setting the filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    pcap_loop(handle, -1, process_packet, NULL);
    pcap_close(handle);

    return EXIT_SUCCESS;
}