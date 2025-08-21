//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: innovative
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Our custom packet capture callback function
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    // Print the packet timestamp
    printf("%s\n", ctime((const time_t *) &header->ts));

    // Print the packet length
    printf("Packet length: %d\n", header->len);

    // Print the packet data
    for (int i = 0; i < header->len; i++) {
        printf("%02x ", packet[i]);
    }

    printf("\n");
}

int main() {
    // Open the network device for capturing
    char *device = pcap_lookupdev(NULL);
    if (device == NULL) {
        fprintf(stderr, "Could not find a suitable device.\n");
        return EXIT_FAILURE;
    }

    // Create a packet capture handle
    pcap_t *handle = pcap_open_live(device, BUFSIZ, 1, 1000, NULL);
    if (handle == NULL) {
        fprintf(stderr, "Could not open the device for capturing.\n");
        return EXIT_FAILURE;
    }

    // Set the packet capture filter
    const char *filter = "tcp and port 80";
    struct bpf_program fp;
    if (pcap_compile(handle, &fp, filter, 1, 0) == -1) {
        fprintf(stderr, "Could not compile the filter.\n");
        return EXIT_FAILURE;
    }

    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not set the filter.\n");
        return EXIT_FAILURE;
    }

    // Start capturing packets
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close the packet capture handle
    pcap_close(handle);

    return EXIT_SUCCESS;
}