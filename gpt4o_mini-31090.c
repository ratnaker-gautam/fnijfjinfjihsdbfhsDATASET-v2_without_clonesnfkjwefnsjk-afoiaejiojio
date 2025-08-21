//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <string.h>

#define MAX_PACKET_SIZE 65536

// Structure to hold captured packet information
struct packet_info {
    struct pcap_pkthdr header;
    unsigned char *data;
};

// Function to process each captured packet
void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct packet_info *pkt_info = (struct packet_info *)args;
    pkt_info->header = *header;
    pkt_info->data = (unsigned char *)malloc(header->len);
    
    if (pkt_info->data == NULL) {
        perror("Unable to allocate memory for packet data");
        return;
    }
    
    memcpy(pkt_info->data, packet, header->len);

    // Print packet details
    fprintf(stdout, "\nCaptured Packet Length: %d bytes\n", header->len);
    fprintf(stdout, "Capture Time: ");
    fprintf(stdout, "%s", ctime((const time_t *)&header->ts.tv_sec));

    // Print packet content in hex format
    fprintf(stdout, "Packet Data: ");
    for (size_t i = 0; i < header->len; i++) {
        fprintf(stdout, "%02x ", pkt_info->data[i]);
        if ((i + 1) % 16 == 0) {
            fprintf(stdout, "\n              ");
        }
    }
    fprintf(stdout, "\n");

    free(pkt_info->data);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the device for capturing
    handle = pcap_open_live(dev, MAX_PACKET_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    struct packet_info pkt_info;

    fprintf(stdout, "Starting the packet capture on interface: %s\n", dev);
    fprintf(stdout, "Press Ctrl+C to stop the capture...\n");

    // Start capturing packets
    pcap_loop(handle, 0, process_packet, (u_char *)&pkt_info);

    // Cleanup and close the device
    pcap_close(handle);
    fprintf(stdout, "Finished capturing packets.\n");

    return EXIT_SUCCESS;
}