//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_PACKET_SIZE 65536
#define ERR_BUF_SIZE 256

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ether_header {
        u_int8_t  ether_dhost[6]; /* destination ethernet address */
        u_int8_t  ether_shost[6]; /* source ethernet address */
        u_int16_t ether_type;      /* ethernet type */
    };

    const struct ether_header *eptr = (struct ether_header *) packet;
    
    // Display the length of the packet
    printf("Packet Length: [%d]\n", header->len);
    
    // Print the source MAC address
    printf("Source MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
        eptr->ether_shost[0], eptr->ether_shost[1], eptr->ether_shost[2],
        eptr->ether_shost[3], eptr->ether_shost[4], eptr->ether_shost[5]);
    
    // Print the destination MAC address
    printf("Destination MAC: %02x:%02x:%02x:%02x:%02x:%02x\n",
        eptr->ether_dhost[0], eptr->ether_dhost[1], eptr->ether_dhost[2],
        eptr->ether_dhost[3], eptr->ether_dhost[4], eptr->ether_dhost[5]);
    
    printf("\n");
}

void start_capture(const char *device) {
    char errbuf[ERR_BUF_SIZE];
    pcap_t *handle;

    // Open the device for capturing
    handle = pcap_open_live(device, MAX_PACKET_SIZE, 1, 1000, errbuf);
    
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        exit(EXIT_FAILURE);
    }

    // Start capturing packets
    pcap_loop(handle, 10, packet_handler, NULL);

    // Close the handle
    pcap_close(handle);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *device = argv[1];

    printf("Starting packet capture on %s...\n", device);
    start_capture(device);

    return 0;
}