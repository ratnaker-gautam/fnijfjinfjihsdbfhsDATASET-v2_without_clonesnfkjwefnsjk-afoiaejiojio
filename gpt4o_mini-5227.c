//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t running = 1;

void signal_handler(int signum) {
    running = 0;  // Set running to false when CTRL+C is pressed
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header = (struct ip *)(packet + 14); // 14 bytes ethernet header
    struct tcphdr *tcp_header = (struct tcphdr *)(packet + 14 + ip_header->ip_hl * 4);

    char src_ip[INET_ADDRSTRLEN];
    char dst_ip[INET_ADDRSTRLEN];

    inet_ntop(AF_INET, &ip_header->ip_src, src_ip, sizeof(src_ip));
    inet_ntop(AF_INET, &ip_header->ip_dst, dst_ip, sizeof(dst_ip));

    printf("Captured TCP Packet: \n");
    printf("Source IP: %s, Source Port: %d\n", src_ip, ntohs(tcp_header->source));
    printf("Destination IP: %s, Destination Port: %d\n", dst_ip, ntohs(tcp_header->dest));
    printf("Packet Length: %d bytes\n", header->len);
    printf("-----------------------------------------------\n");
}

void capture_packets(const char *device) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the device for packet capturing
    handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        exit(EXIT_FAILURE);
    }

    // Set a filter for TCP packets
    struct bpf_program fp;
    char filter_exp[] = "tcp";
    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) < 0) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        exit(EXIT_FAILURE);
    }

    // Set the compiled filter
    if (pcap_setfilter(handle, &fp) < 0) {
        fprintf(stderr, "Could not install filter: %s\n", pcap_geterr(handle));
        exit(EXIT_FAILURE);
    }

    // Start the packet capturing loop
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close pcap handle
    pcap_freecode(&fp);
    pcap_close(handle);
}

int main(int argc, char *argv[]) {
    // Set up signal handling for graceful exit
    signal(SIGINT, signal_handler);
    
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <network-device>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *device = argv[1];

    printf("Capturing TCP packets on device: %s\n", device);

    // Call the capture function
    capture_packets(device);

    printf("Packet capture stopped. Exiting...\n");
    
    return 0;
}