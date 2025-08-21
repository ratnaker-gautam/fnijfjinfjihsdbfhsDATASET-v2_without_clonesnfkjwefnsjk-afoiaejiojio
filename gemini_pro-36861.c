//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Cyberpunk
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PROMISCUOUS 1
#define SNAPLEN 65535

// Cyberpunk-style packet handler
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("** Cyberpunk Packet Interceptor Engaged **\n");
    printf("Data Size: %d bytes\n", header->len);
    printf("Timestamp: %s\n", ctime((const time_t *)&header->ts.tv_sec));

    // Print packet contents in a Cyberpunk-style hex dump
    printf("Packet Contents:\n");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
        if ((i + 1) % 16 == 0) {
            printf("\n");
        }
    }
    printf("\n\n");
}

int main() {
    // Open the device with promiscuous mode enabled
    char *device = pcap_lookupdev(NULL);
    if (!device) {
        printf("Error: Could not find a suitable device.\n");
        return EXIT_FAILURE;
    }
    pcap_t *handle = pcap_open_live(device, SNAPLEN, PROMISCUOUS, 100, NULL);
    if (!handle) {
        printf("Error: Could not open the device.\n");
        return EXIT_FAILURE;
    }

    // Set the filter to capture all packets
    const char *filter = "any";
    if (pcap_compile(handle, &filter, 1, 0, NULL) == -1) {
        printf("Error: Could not compile the filter.\n");
        return EXIT_FAILURE;
    }
    if (pcap_setfilter(handle, &filter) == -1) {
        printf("Error: Could not set the filter.\n");
        return EXIT_FAILURE;
    }

    // Start the packet capture loop
    printf("** Capturing Packets... **\n");
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_close(handle);
    return EXIT_SUCCESS;
}