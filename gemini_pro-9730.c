//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: creative
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>

// A custom callback function to process captured packets.
void packet_handler(u_char *user, const struct pcap_pkthdr *header, const u_char *bytes) {
    // Your code to process the incoming bytes of the packet goes here...

    // As an example, we'll print few bytes of the packet data.
    printf("First 20 bytes of the packet data: ");
    for (int i = 0; i < 20 && i < header->len; i++) {
        printf("%02X ", bytes[i]);
    }
    printf("\n");
}

// Entry point of our program.
int main(int argc, char **argv) {
    char *device_name;
    char errbuf[PCAP_ERRBUF_SIZE];
    
    // Get the device name from the command line argument, if provided.
    if (argc > 1) {
        device_name = argv[1];
    }
    // Otherwise, use the default device.
    else {
        device_name = pcap_lookupdev(errbuf);
    }

    // Open the network device for packet capture.
    pcap_t *handle = pcap_open_live(device_name, 1500, 1, 1000, errbuf);
    
    // Check if the device was opened successfully.
    if (!handle) {
        fprintf(stderr, "Error opening the network device: %s\n", errbuf);
        exit(1);
    }

    // Start packet capture in a loop.
    while (1) {
        // Wait for packets to arrive.
        int res = pcap_dispatch(handle, -1, packet_handler, NULL);
        
        // Check if there was an error during packet capture.
        if (res < 0) {
            fprintf(stderr, "Error capturing packets: %s\n", pcap_geterr(handle));
            exit(1);
        }
    }

    // Close the network device when done.
    pcap_close(handle);

    return 0;
}