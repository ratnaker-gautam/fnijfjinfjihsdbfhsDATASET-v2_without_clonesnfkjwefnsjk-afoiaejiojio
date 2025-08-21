//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_PKT_SIZE 65535
#define SNAPLEN 1514
#define TRUE 1
#define FALSE 0

// Function to print the packet details
void print_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet Size: %d\n", header->len);
    printf("Packet Data: ");
    for (int i = 0; i < header->len; i++) {
        printf("%02x ", packet[i]);
    }
    printf("\n");
}

// Function to handle the captured packets
void handle_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    // Check for the specific signature in the packet data
    if (memcmp(packet, "GET /", 5) == 0) {
        printf("Possible intrusion detected!\n");
    }
}

int main() {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program filter;

    // Open the network device for packet capture
    handle = pcap_open_live(dev, SNAPLEN, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error opening device: %s\n", errbuf);
        exit(1);
    }

    // Compile the filter to capture only HTTP packets
    if (pcap_compile(handle, &filter, "tcp port 80", 1, 0) == -1) {
        printf("Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Apply the filter to the capture session
    if (pcap_setfilter(handle, &filter) == -1) {
        printf("Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Start capturing packets
    pcap_loop(handle, -1, handle_packet, NULL);

    // Close the capture session
    pcap_freecode(&filter);
    pcap_close(handle);

    return 0;
}