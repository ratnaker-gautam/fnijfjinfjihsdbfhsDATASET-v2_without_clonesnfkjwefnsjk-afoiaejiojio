//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_PKT_SIZE 1024

struct packet_info {
    char src_ip[16];
    char dst_ip[16];
    char src_port[6];
    char dst_port[6];
    char protocol[10];
    int packet_size;
};

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct packet_info packet_info;
    char *ptr;

    // Extract source IP address
    ptr = (char *)&packet[12];
    strncpy(packet_info.src_ip, ptr, 16);

    // Extract destination IP address
    ptr = (char *)&packet[16];
    strncpy(packet_info.dst_ip, ptr, 16);

    // Extract source port
    ptr = (char *)&packet[28];
    strncpy(packet_info.src_port, ptr, 6);

    // Extract destination port
    ptr = (char *)&packet[30];
    strncpy(packet_info.dst_port, ptr, 6);

    // Extract protocol
    ptr = (char *)&packet[34];
    strncpy(packet_info.protocol, ptr, 10);

    // Extract packet size
    packet_info.packet_size = header->len;

    printf("Source IP: %s\n", packet_info.src_ip);
    printf("Destination IP: %s\n", packet_info.dst_ip);
    printf("Source Port: %s\n", packet_info.src_port);
    printf("Destination Port: %s\n", packet_info.dst_port);
    printf("Protocol: %s\n", packet_info.protocol);
    printf("Packet Size: %d\n\n", packet_info.packet_size);
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_str[100];
    struct bpf_program filter;

    // Open the network interface for capturing packets
    handle = pcap_open_live("eth0", BUFSIZ, 1, 0, errbuf);

    if (handle == NULL) {
        fprintf(stderr, "Error opening network interface: %s\n", errbuf);
        exit(1);
    }

    // Compile the filter expression
    strcpy(filter_str, "tcp");
    if (pcap_compile(handle, &filter, filter_str, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Error compiling filter expression: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set the filter
    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Loop to capture and display packets
    while (1) {
        if (pcap_loop(handle, 0, packet_handler, NULL) == -1) {
            fprintf(stderr, "Error capturing packets: %s\n", pcap_geterr(handle));
            exit(1);
        }
    }

    return 0;
}