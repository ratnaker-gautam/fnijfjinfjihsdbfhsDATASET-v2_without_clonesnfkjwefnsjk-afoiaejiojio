//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pcap.h>
#include <time.h>

#define MAX_PACKET_SIZE 65535

// Structure to hold the packet data
struct packet_data {
    unsigned char *data;
    int len;
    struct pcap_pkthdr header;
};

// Function to print the packet data
void print_packet(struct packet_data *packet) {
    printf("Packet length: %d\n", packet->len);
    printf("Packet data:\n");
    for (int i = 0; i < packet->len; i++) {
        printf("%02x ", packet->data[i]);
    }
    printf("\n");
}

// Function to handle incoming packets
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *data) {
    // Allocate memory for the packet data
    struct packet_data *packet = malloc(sizeof(struct packet_data));
    packet->data = malloc(header->caplen);
    packet->len = header->caplen;
    packet->header = *header;

    // Copy the packet data into the structure
    memcpy(packet->data, data, header->caplen);

    // Print the packet data
    print_packet(packet);

    // Free the memory allocated for the packet data
    free(packet->data);
    free(packet);
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user has provided the correct number of arguments
    if (argc != 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        return -1;
    }

    // Get the interface name from the command line arguments
    char *interface = argv[1];

    // Open the network interface
    pcap_t *handle = pcap_open_live(interface, MAX_PACKET_SIZE, 1, 1000, NULL);
    if (handle == NULL) {
        printf("Error opening the network interface: %s\n", pcap_geterr(handle));
        return -1;
    }

    // Set the filter expression
    struct bpf_program filter;
    if (pcap_compile(handle, &filter, "tcp and dst port 80", 1, 0) == -1) {
        printf("Error compiling the filter expression: %s\n", pcap_geterr(handle));
        return -1;
    }
    if (pcap_setfilter(handle, &filter) == -1) {
        printf("Error setting the filter: %s\n", pcap_geterr(handle));
        return -1;
    }

    // Start the packet capture loop
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close the network interface
    pcap_close(handle);

    return 0;
}