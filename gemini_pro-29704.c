//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: minimalist
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SNAP_LEN 65535

/*
 * This function will be called for each packet that is captured.
 */
void packet_handler(
    u_char *user,
    const struct pcap_pkthdr *header,
    const u_char *bytes
) {
    // Timestamp
    struct tm *local_time;
    local_time = localtime(&header->ts.tv_sec);

    // Ethernet header
    printf("Destination MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
        bytes[0], bytes[1], bytes[2], bytes[3], bytes[4], bytes[5]);
    printf("Source MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
        bytes[6], bytes[7], bytes[8], bytes[9], bytes[10], bytes[11]);

    // IP header
    printf("IP version: %d\n", bytes[14] >> 4);
    printf("IP header length: %d bytes\n", (bytes[14] & 0x0F) * 4);
    printf("Source IP: %d.%d.%d.%d\n",
        bytes[26], bytes[27], bytes[28], bytes[29]);
    printf("Destination IP: %d.%d.%d.%d\n",
        bytes[30], bytes[31], bytes[32], bytes[33]);

    // TCP header
    printf("Source port: %d\n", bytes[34] * 256 + bytes[35]);
    printf("Destination port: %d\n", bytes[36] * 256 + bytes[37]);

    // Print data
    printf("Data (first 16 bytes): ");
    for (int i = 0; i < 16; i++) {
        printf("%02x ", bytes[i + 54]);
    }
    printf("\n");
}

int main() {
    char *device;
    pcap_t *handle;
    struct bpf_program filter;
    char filter_exp[] = "tcp";

    // Find a suitable device to capture from
    device = pcap_lookupdev(NULL);
    if (device == NULL) {
        printf("pcap_lookupdev() failed\n");
        return -1;
    }

    // Open the device for capturing
    handle = pcap_open_live(device, MAX_SNAP_LEN, 1, 1000, NULL);
    if (handle == NULL) {
        printf("pcap_open_live() failed\n");
        return -1;
    }

    // Compile the filter expression
    if (pcap_compile(handle, &filter, filter_exp, 0, 0) == -1) {
        printf("pcap_compile() failed\n");
        return -1;
    }

    // Set the filter
    if (pcap_setfilter(handle, &filter) == -1) {
        printf("pcap_setfilter() failed\n");
        return -1;
    }

    // Start capturing packets
    printf("Capturing packets on %s\n", device);
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close the device
    pcap_close(handle);

    return 0;
}