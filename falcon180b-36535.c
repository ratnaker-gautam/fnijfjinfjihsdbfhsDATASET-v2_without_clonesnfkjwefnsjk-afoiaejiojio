//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <string.h>

#define MAX_PACKET_SIZE 65535

struct packet_info {
    unsigned int count;
    unsigned int bytes;
};

void print_packet_info(struct packet_info *info) {
    printf("Total packets captured: %u\n", info->count);
    printf("Total bytes captured: %u\n", info->bytes);
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct packet_info *info = (struct packet_info *) args;

    info->count++;
    info->bytes += header->caplen;
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_str[100];
    struct bpf_program filter;
    struct packet_info info = { 0 };
    int link_type;

    // Open capture device
    handle = pcap_open_live("eth0", BUFSIZ, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error opening capture device: %s\n", errbuf);
        exit(1);
    }

    // Get link layer type
    link_type = pcap_datalink(handle);
    printf("Link layer type: %d\n", link_type);

    // Set capture filter
    sprintf(filter_str, "tcp port 80");
    if (pcap_compile(handle, &filter, filter_str, 0, 0) == -1) {
        printf("Error compiling capture filter: %s\n", pcap_geterr(handle));
        exit(1);
    }
    if (pcap_setfilter(handle, &filter) == -1) {
        printf("Error setting capture filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Start capture loop
    pcap_loop(handle, -1, packet_handler, &info);

    // Print packet info
    print_packet_info(&info);

    // Close capture device
    pcap_freecode(&filter);
    pcap_close(handle);

    return 0;
}