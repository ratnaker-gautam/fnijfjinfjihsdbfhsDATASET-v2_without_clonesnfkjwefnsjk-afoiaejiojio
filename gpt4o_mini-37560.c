//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: artistic
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PACKET_SIZE 65536

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);

int main(int argc, char *argv[]) {
    char *dev;                  // Device to sniff on
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle;            // Handle for pcap
    struct bpf_program filter;  // Compiled filter
    char filter_exp[] = "ip";  // Filter expression

    // Select the device
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Couldn't find device: %s\n", errbuf);
        return 1;
    }

    // Open the device for capturing
    handle = pcap_open_live(dev, MAX_PACKET_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return 1;
    }

    // Compile and set the filter
    if (pcap_compile(handle, &filter, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Could not parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 1;
    }
    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "Could not install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return 1;
    }

    printf("Listening on %s... Press Ctrl+C to stop.\n", dev);
    
    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the pcap handle
    pcap_close(handle);
    return 0;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    // Get the timestamp
    time_t timestamp = header->ts.tv_sec;
    struct tm *tm_info = localtime(&timestamp);
    char time_string[25];
    strftime(time_string, sizeof(time_string), "%Y-%m-%d %H:%M:%S", tm_info);

    // Print the packet details
    printf("🎨 Packet captured at %s.%06ld:\n", time_string, header->ts.tv_usec);
    printf("   Packet Length: %d bytes\n", header->len);
    printf("   Packet Data:\n");

    // Print packet data in hex format
    for (int i = 0; i < header->len; ++i) {
        if (i % 16 == 0) {
            printf("\n   ");
        }
        printf("%02x ", packet[i]);
    }
    printf("\n\n🌟 ---------------------------------------------------------- 🌟\n\n");
}