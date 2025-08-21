//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <arpa/inet.h>

// Custom data structure to store packet information
typedef struct {
    struct pcap_pkthdr header;  // Packet header
    const u_char *payload;      // Packet payload
} Packet;

// Function to capture packets
void capture_packets(char *interface, char *filter) {
    const char *device = interface;
    const char *bpf_filter = filter;
    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];

    // Open the device for capturing packets
    handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    // Compile the filter expression
    struct bpf_program fp;
    if (pcap_compile(handle, &fp, bpf_filter, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set the filter on the device
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Start capturing packets
    int count = 0;
    while (1) {
        struct pcap_pkthdr *header;
        const u_char *payload;

        // Retrieve the next packet
        int res = pcap_next_ex(handle, &header, &payload);
        if (res == -1) {
            fprintf(stderr, "Error capturing packet: %s\n", pcap_geterr(handle));
            break;
        } else if (res == 0) {
            continue;  // No packet received
        } else {
            // Process the packet
            Packet packet = {*header, payload};
            process_packet(packet);
            count++;
        }
    }

    // Print the number of packets captured
    printf("Captured %d packets\n", count);

    // Close the device
    pcap_close(handle);
}

// Function to process a packet
void process_packet(Packet packet) {
    // Extract the IP addresses from the packet
    struct in_addr source_ip;
    struct in_addr destination_ip;
    memcpy(&source_ip, packet.payload + 12, 4);
    memcpy(&destination_ip, packet.payload + 16, 4);

    // Extract the port numbers from the packet
    unsigned short source_port = ntohs(*(unsigned short *)(packet.payload + 20));
    unsigned short destination_port = ntohs(*(unsigned short *)(packet.payload + 22));

    // Print the packet information
    printf("Packet %d:\n", packet.header.caplen);
    printf("Source IP: %s\n", inet_ntoa(source_ip));
    printf("Source port: %d\n", source_port);
    printf("Destination IP: %s\n", inet_ntoa(destination_ip));
    printf("Destination port: %d\n", destination_port);
    printf("Payload:\n");
    for (int i = 0; i < packet.header.caplen; i++) {
        printf("%02x ", packet.payload[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <interface> <filter>\n", argv[0]);
        exit(1);
    }

    capture_packets(argv[1], argv[2]);

    return 0;
}