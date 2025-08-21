//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <string.h>
#include <signal.h>

#define MAX_PACKET_SIZE 65536

static volatile int keep_running = 1;

void sigint_handler(int signum) {
    keep_running = 0;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_header;
    struct tcphdr *tcp_header;
    char src_ip[INET_ADDRSTRLEN], dst_ip[INET_ADDRSTRLEN];

    // Start packet analysis
    ip_header = (struct ip *)(packet + 14); // Skip Ethernet header
    tcp_header = (struct tcphdr *)(packet + 14 + (ip_header->ip_hl * 4));

    // Convert source and destination IP addresses to readable format
    inet_ntop(AF_INET, &(ip_header->ip_src), src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ip_header->ip_dst), dst_ip, INET_ADDRSTRLEN);

    // Print the packet details
    printf("Packet captured:\n");
    printf("Source IP: %s\n", src_ip);
    printf("Destination IP: %s\n", dst_ip);
    printf("Source Port: %d\n", ntohs(tcp_header->source));
    printf("Destination Port: %d\n", ntohs(tcp_header->dest));
    printf("--------------------------------------------------------\n");
}

void start_capture(const char *interface) {
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];

    // Open the capture interface
    handle = pcap_open_live(interface, MAX_PACKET_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", interface, errbuf);
        exit(EXIT_FAILURE);
    }

    printf("Starting packet capture on %s...\n", interface);

    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_close(handle);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Handle SIGINT (Ctrl+C)
    signal(SIGINT, sigint_handler);

    // Start the capture
    start_capture(argv[1]);

    while (keep_running) {
        // Allow the program to run until interrupted
        sleep(1);
    }

    printf("Stopping packet capture...\n");

    return 0;
}