//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>

// Function to print the packet data
void print_packet_data(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    int i = 0;
    printf("Packet data:\n");
    for (i = 0; i < header->caplen; i++) {
        printf("%02x ", packet[i]);
    }
    printf("\n");
}

// Function to process each packet
void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet received:\n");
    print_packet_data(args, header, packet);
}

// Main function
int main(int argc, char *argv[]) {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program filter;

    // Open the network interface
    handle = pcap_open_live(dev, 65535, 1, 1000, errbuf);
    if (handle == NULL) {
        printf("Error opening interface: %s\n", errbuf);
        exit(1);
    }

    // Compile the filter expression
    if (pcap_compile(handle, &filter, "tcp port 80", 1, 0)!= 0) {
        printf("Error compiling filter expression: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set the filter for the network interface
    if (pcap_setfilter(handle, &filter)!= 0) {
        printf("Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Start capturing packets
    if (pcap_loop(handle, -1, process_packet, NULL)!= 0) {
        printf("Error capturing packets: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Close the network interface
    pcap_close(handle);

    return 0;
}