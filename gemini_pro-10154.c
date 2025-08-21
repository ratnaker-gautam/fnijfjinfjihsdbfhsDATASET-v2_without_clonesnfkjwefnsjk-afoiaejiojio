//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// A simple struct to hold packet data
typedef struct {
    uint32_t src_ip;
    uint32_t dst_ip;
    uint16_t src_port;
    uint16_t dst_port;
    uint8_t protocol;
    uint16_t payload_length;
} packet_data;

// A function to print packet data in a mathematical style
void print_packet(packet_data data) {
    // Calculate the Euclidean distance between the source and destination IP addresses
    double dist = sqrt(pow(data.src_ip - data.dst_ip, 2));

    // Calculate the cross-product of the source and destination ports
    double cross = data.src_port * data.dst_port;

    // Calculate the dot product of the protocol and payload length
    double dot = data.protocol * data.payload_length;

    // Print the packet data in a neat and stylish format
    printf("Packet Data:\n");
    printf(" - Source IP: %u\n", data.src_ip);
    printf(" - Destination IP: %u\n", data.dst_ip);
    printf(" - Euclidean Distance: %.2f\n", dist);
    printf(" - Source Port: %u\n", data.src_port);
    printf(" - Destination Port: %u\n", data.dst_port);
    printf(" - Cross-Product: %.2f\n", cross);
    printf(" - Protocol: %u\n", data.protocol);
    printf(" - Payload Length: %u\n", data.payload_length);
    printf(" - Dot Product: %.2f\n", dot);
}

// The main function
int main(int argc, char *argv[]) {
    // Check if the user has provided an input file
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    // Open the input file for reading
    char *input_file = argv[1];
    pcap_t *handle = pcap_open_offline(input_file, NULL);
    if (handle == NULL) {
        printf("Error opening input file\n");
        return 1;
    }

    // Loop through the packets in the file
    const uint8_t *packet;
    struct pcap_pkthdr header;
    while ((packet = pcap_next(handle, &header)) != NULL) {
        // Parse the packet data into a packet_data struct
        packet_data data;
        data.src_ip = ntohl(*(uint32_t *)(packet + 12));
        data.dst_ip = ntohl(*(uint32_t *)(packet + 16));
        data.src_port = ntohs(*(uint16_t *)(packet + 34));
        data.dst_port = ntohs(*(uint16_t *)(packet + 36));
        data.protocol = *(uint8_t *)(packet + 23);
        data.payload_length = header.len - 40;

        // Print the packet data
        print_packet(data);
    }

    // Close the input file
    pcap_close(handle);

    return 0;
}