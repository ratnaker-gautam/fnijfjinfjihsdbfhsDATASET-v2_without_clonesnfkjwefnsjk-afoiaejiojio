//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>

// Custom packet handler
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct tm *local_time;
    char time_string[100];
    int i;

    // Retrieve timestamp
    local_time = localtime(&header->ts.tv_sec);
    strftime(time_string, sizeof(time_string), "%Y-%m-%d %H:%M:%S", local_time);

    // Print packet capture details
    printf("\nPacket capture details:\n");
    printf("Time: %s\n", time_string);
    printf("Capture length: %d bytes\n", header->caplen);
    printf("Actual packet length: %d bytes\n", header->len);

    // Print packet payload
    printf("Packet payload:\n");
    for (i = 0; i < header->caplen; i++) {
        printf("%02X ", packet[i]);
        if ((i + 1) % 16 == 0) {
            printf("\n");
        }
    }

    // Print newline to separate packets
    printf("\n");
}

int main() {
    char *device;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program fp;

    // Find the default capture device
    device = pcap_lookupdev(errbuf);
    if (device == NULL) {
        fprintf(stderr, "Error finding capture device: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    // Open the capture device
    handle = pcap_open_live(device, 65535, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening capture device: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    // Compile the filter expression
    if (pcap_compile(handle, &fp, "tcp and port 80", 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Set the filter
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Start capturing packets
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close the capture device
    pcap_close(handle);

    return EXIT_SUCCESS;
}