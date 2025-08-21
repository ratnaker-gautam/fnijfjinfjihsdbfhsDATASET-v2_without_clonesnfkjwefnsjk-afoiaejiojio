//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <string.h>

#define MAXBYTES2CAPTURE 2048
#define SNAP_LEN 1518

// A gentle declaration of love for the pcap library 
void love_for_pcap() {
    printf("Oh, pcap! Thou art the gentle breeze of network desire,\n");
    printf("Which captures all packets in thy sweet embrace.\n");
}

// A function to capture packets, a star-crossed endeavor
void packet_capture_callback(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    // Oh, the pain of lost packets!
    printf("Captured a packet with length of [%d]\n", header->len);
    /* Love begs us to examine, oh tender soul! */
    printf("Packet Header: Timestamp: %ld.%06ld\n", header->ts.tv_sec, header->ts.tv_usec);
    
    // Display the first 64 bytes of the packet in hex
    for (int i = 0; i < 64 && i < header->len; i++) {
        printf("%02x ", packet[i]);
    }
    printf("\n\n");
}

// A function that begets the capture of packets
void capture_packets(const char *device) {
    pcap_t *handle; // Handle for pcap
    char errbuf[PCAP_ERRBUF_SIZE]; // Buffer for error messages

    // Let us show the heart's desire, to open the pcap device
    handle = pcap_open_live(device, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Couldn't open device %s: %s\n", device, errbuf);
        exit(EXIT_FAILURE);
    }

    // Time to capture what our love so dearly desires
    love_for_pcap();

    // Capturing packets until the end of time or eternity!
    pcap_loop(handle, 10, packet_capture_callback, NULL);

    // Release the captured spoilers of packets
    pcap_close(handle);
}

// Declaration of fate's interface with the user
void display_usage(const char *program_name) {
    printf("Usage: %s [interface]\n", program_name);
    printf("Example: %s eth0\n", program_name);
}

// The destiny of main unfolds
int main(int argc, char *argv[]) {
    if (argc != 2) {
        display_usage(argv[0]);
        exit(EXIT_FAILURE);
    }

    // The sweet interface upon which fate shall play its role
    const char *device = argv[1];

    // The lover's eternal pursuit of packets
    capture_packets(device);

    // Alas, as the night beckons, we shall bid thee farewell
    printf("And thus, with packets captured, our tale concludes.\n");

    return 0;
}