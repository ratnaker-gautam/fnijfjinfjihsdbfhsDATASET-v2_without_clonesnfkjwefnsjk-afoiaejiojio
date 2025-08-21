//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: futuristic
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_BYTES 2048

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    // Get the timestamp of the packet
    struct tm *tm = gmtime(&header->ts.tv_sec);
    char timestamp[32];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm);

    // Get the source and destination IP addresses
    struct in_addr src_addr, dst_addr;
    memcpy(&src_addr, packet + 12, 4);
    memcpy(&dst_addr, packet + 16, 4);

    // Get the source and destination ports
    u_int16_t src_port = ntohs(*(u_int16_t *)(packet + 34));
    u_int16_t dst_port = ntohs(*(u_int16_t *)(packet + 36));

    // Print the packet information
    printf("%s | %s:%u -> %s:%u | %d bytes\n", timestamp, inet_ntoa(src_addr), src_port, inet_ntoa(dst_addr), dst_port, header->len);
}

int main() {
    // Open the network interface
    char *device = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle = pcap_open_live(device, MAX_BYTES, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    // Set the filter
    struct bpf_program filter;
    char *filter_exp = "tcp";
    if (pcap_compile(handle, &filter, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }
    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Start capturing packets
    pcap_loop(handle, -1, process_packet, NULL);

    // Close the network interface
    pcap_close(handle);

    return EXIT_SUCCESS;
}