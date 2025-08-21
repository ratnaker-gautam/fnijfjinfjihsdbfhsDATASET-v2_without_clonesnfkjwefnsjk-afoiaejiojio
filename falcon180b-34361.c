//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_PKT_SIZE 65535
#define SNAPLEN 65535
#define TRUE 1
#define FALSE 0

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet received:\n");
    printf("Length: %d\n", header->len);
    printf("Data: ");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_str[50] = "tcp";
    struct bpf_program filter;

    // Open device for capturing
    handle = pcap_open_live(argv[1], SNAPLEN, TRUE, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error: %s\n", errbuf);
        exit(1);
    }

    // Compile filter expression
    if (pcap_compile(handle, &filter, filter_str, 0, 0) == -1) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set filter
    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Loop to capture packets
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close device
    pcap_close(handle);
    return 0;
}