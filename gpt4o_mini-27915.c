//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>

#define SNAP_LEN 1518

volatile sig_atomic_t stop_flag = 0;

void handle_sigint(int sig) {
    stop_flag = 1;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct pcap_pkthdr pkt_header = *header;

    // Print packet length and timestamp
    printf("Packet Length: %d bytes\n", pkt_header.len);
    printf("Timestamp: %ld.%06ld\n", pkt_header.ts.tv_sec, pkt_header.ts.tv_usec);

    // Display first 16 bytes of packet in hexadecimal format
    printf("Packet Data: ");
    for (int i = 0; i < SNAP_LEN && i < pkt_header.len; i++) {
        printf("%02x ", packet[i]);
        if ((i + 1) % 16 == 0) {
            printf("\n              ");
        }
    }
    printf("\n\n");
}

void start_capture(const char *device) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the device for capturing
    handle = pcap_open_live(device, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        exit(EXIT_FAILURE);
    }

    // Capture packets until interrupted
    while (!stop_flag) {
        pcap_loop(handle, 10, packet_handler, NULL);
    }

    // Close the capture handle
    pcap_close(handle);
    printf("Capture ended.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <network_device>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *device = argv[1];

    // Set up signal handling for graceful exit
    signal(SIGINT, handle_sigint);

    printf("Starting packet capture on device: %s\n", device);
    start_capture(device);

    return EXIT_SUCCESS;
}