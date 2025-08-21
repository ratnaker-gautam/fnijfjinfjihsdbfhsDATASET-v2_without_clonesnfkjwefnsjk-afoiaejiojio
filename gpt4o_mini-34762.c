//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_PACKET_SIZE 65536

typedef struct {
    const u_char *data;
    struct pcap_pkthdr header;
} Packet;

void packet_capture_callback(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_packet_info(const Packet *packet);
void print_payload(const Packet *packet);

int main(int argc, char *argv[]) {
    char *dev;                  // Name of the device
    char errbuf[PCAP_ERRBUF_SIZE]; // Buffer for error messages
    pcap_t *handle;            // Handle for packet capture
    int num_packets = 10;      // Number of packets to capture

    // Check for appropriate number of arguments
    if (argc > 2) {
        fprintf(stderr, "Usage: %s [interface]\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Getting the device to capture from
    dev = (argc == 2) ? argv[1] : pcap_lookupdev(errbuf);

    if (dev == NULL) {
        fprintf(stderr, "Couldn't find device: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    printf("Using device: %s\n", dev);

    // Open the device for packet capture
    handle = pcap_open_live(dev, MAX_PACKET_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Set a filter for TCP packets (can be modified for other types)
    struct bpf_program fp;
    if (pcap_compile(handle, &fp, "tcp", 0, PCAP_VERSION_MAJOR) == -1) {
        fprintf(stderr, "Could not parse filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Could not install filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Start the packet capture
    printf("Capturing packets...\n");
    pcap_loop(handle, num_packets, packet_capture_callback, NULL);

    // Cleanup
    pcap_freecode(&fp);
    pcap_close(handle);
    printf("Capture completed.\n");

    return EXIT_SUCCESS;
}

// Callback function for packet capture
void packet_capture_callback(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    Packet pkt;
    pkt.data = packet;
    pkt.header = *header;

    print_packet_info(&pkt);
    print_payload(&pkt);
}

// Function to print packet information
void print_packet_info(const Packet *packet) {
    printf("Packet captured:\n");
    printf("Length: %d bytes\n", packet->header.len);
    printf("Captured Length: %d bytes\n", packet->header.caplen);
    printf("Timestamp: %s", ctime((const time_t *)&packet->header.ts.tv_sec));
}

// Function to print payload data in hex and ASCII
void print_payload(const Packet *packet) {
    int i, j;
    printf("Payload data:\n");

    // Iterate through bytes of the payload
    for (i = 0; i < packet->header.caplen; i += 16) {
        // Print hex values
        for (j = 0; j < 16; j++) {
            if (i + j < packet->header.caplen) {
                printf("%02x ", packet->data[i + j]);
            } else {
                printf("   ");
            }
        }
        // Print ASCII representation
        printf(" ");
        for (j = 0; j < 16; j++) {
            if (i + j < packet->header.caplen) {
                char ch = packet->data[i + j];
                printf("%c", (ch >= 32 && ch <= 126) ? ch : '.');
            }
        }
        printf("\n");
    }
    printf("\n");
}