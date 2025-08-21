//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: artistic
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_BYTES_TO_CAPTURE 2048
#define ERROR_BUFFER_SIZE 256

// Embrace the rhythm of packet capturing
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Captured a packet with length of [%d]\n", header->len);

    // Print out the first 16 bytes of the packet in hexadecimal format
    for (int i = 0; i < (header->len >= 16 ? 16 : header->len); i++) {
        printf("%02x ", packet[i]);
    }
    printf("\n\n");
}

// Initialize pcap and start capturing
void start_packet_capture(char *device) {
    char error_buffer[ERROR_BUFFER_SIZE];
    pcap_t *handle;

    // Opening the device for capturing
    handle = pcap_open_live(device, MAX_BYTES_TO_CAPTURE, 1, 1000, error_buffer);
    
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, error_buffer);
        return;
    }

    printf("Listening on device: %s\n", device);

    // Capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Clean up after capture is done
    pcap_close(handle);
}

// The melodic symphony of the main function
int main(int argc, char *argv[]) {
    // The stage is set, check if arguments are provided
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <device>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Choose the device to listen on
    char *device = argv[1];

    // Embark on the packet capturing journey
    start_packet_capture(device);

    return 0;
}