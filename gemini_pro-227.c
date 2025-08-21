//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <libnet.h>
#include <signal.h>

#define SNAPLEN 65535
#define PCAP_ERRBUF_SIZE 256

// Global variables
pcap_t *handle;
struct pcap_pkthdr *header;
const unsigned char *packet;
char errbuf[PCAP_ERRBUF_SIZE];
int promiscuous = 1;

// Signal handler
void signal_handler(int sig) {
    // Signal handling code
    pcap_close(handle);
    exit(0);
}

// Main function
int main() {
    // Register signal handler
    signal(SIGINT, signal_handler);

    // Open the device
    handle = pcap_open_live("eth0", SNAPLEN, promiscuous, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "pcap_open_live(): %s\n", errbuf);
        exit(1);
    }

    // Set filter
    struct bpf_program filter;
    if (pcap_compile(handle, &filter, "tcp[tcpflags] & tcp-syn != 0", 1, 0) == -1) {
        fprintf(stderr, "pcap_compile(): %s\n", pcap_geterr(handle));
        exit(1);
    }
    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "pcap_setfilter(): %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Packet loop
    while (1) {
        // Get the next packet
        int ret = pcap_next_ex(handle, &header, &packet);
        if (ret == 1) {
            // Process the packet
            struct libnet_ipv4_hdr *ip_hdr = (struct libnet_ipv4_hdr *) (packet + 14);
            struct libnet_tcp_hdr *tcp_hdr = (struct libnet_tcp_hdr *) (packet + 14 + (ip_hdr->ip_hl << 2));

            // Check for SYN flood
            if (tcp_hdr->th_flags & TH_SYN) {
                // Check for duplicate source IP addresses
                struct pcap_pkthdr *curr_header;
                const unsigned char *curr_packet;
                for (int i = 0; i < 100; i++) {
                    if (pcap_next_ex(handle, &curr_header, &curr_packet) == 1) {
                        struct libnet_ipv4_hdr *curr_ip_hdr = (struct libnet_ipv4_hdr *) (curr_packet + 14);
                        struct libnet_tcp_hdr *curr_tcp_hdr = (struct libnet_tcp_hdr *) (curr_packet + 14 + (curr_ip_hdr->ip_hl << 2));
                        if (curr_ip_hdr->ip_src.s_addr == ip_hdr->ip_src.s_addr && curr_tcp_hdr->th_flags & TH_SYN) {
                            // SYN flood detected
                            printf("SYN flood detected from %s\n", inet_ntoa(ip_hdr->ip_src));
                            break;
                        }
                    }
                }
            }
        } else if (ret == 0) {
            // Timeout
        } else if (ret == -1) {
            // Error
            fprintf(stderr, "pcap_next_ex(): %s\n", pcap_geterr(handle));
        }
    }

    // Close the device
    pcap_close(handle);

    return 0;
}