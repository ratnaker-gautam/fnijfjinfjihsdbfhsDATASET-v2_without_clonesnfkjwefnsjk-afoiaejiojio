//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: secure
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Function to process a single packet
void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *buffer) {
    // Get the timestamp of the packet
    struct timeval timestamp;
    memcpy(&timestamp, &header->ts, sizeof(struct timeval));

    // Get the source and destination IP addresses
    struct in_addr source_ip;
    struct in_addr destination_ip;
    memcpy(&source_ip, buffer + 12, sizeof(struct in_addr));
    memcpy(&destination_ip, buffer + 16, sizeof(struct in_addr));

    // Get the source and destination ports
    u_int16_t source_port = ntohs(*((u_int16_t *)(buffer + 20)));
    u_int16_t destination_port = ntohs(*((u_int16_t *)(buffer + 22)));

    // Get the protocol
    u_int8_t protocol = buffer[9];

    // Print the packet information
    printf("Timestamp: %ld.%06ld\n", timestamp.tv_sec, timestamp.tv_usec);
    printf("Source IP: %s\n", inet_ntoa(source_ip));
    printf("Destination IP: %s\n", inet_ntoa(destination_ip));
    printf("Source Port: %u\n", source_port);
    printf("Destination Port: %u\n", destination_port);
    printf("Protocol: %u\n", protocol);

    if (protocol == IPPROTO_TCP) {
        // Get the TCP sequence number
        u_int32_t sequence_number = ntohl(*((u_int32_t *)(buffer + 24)));

        // Get the TCP acknowledgment number
        u_int32_t acknowledgment_number = ntohl(*((u_int32_t *)(buffer + 28)));

        // Get the TCP flags
        u_int8_t flags = buffer[47];

        // Print the TCP information
        printf("Sequence Number: %u\n", sequence_number);
        printf("Acknowledgment Number: %u\n", acknowledgment_number);
        printf("Flags: %u\n", flags);
    }

    // Print a newline
    printf("\n");
}

int main() {
    // Open the network interface
    pcap_t *handle = pcap_open_live("eth0", 65535, 1, 1000, NULL);
    if (handle == NULL) {
        fprintf(stderr, "Error opening the network interface\n");
        return EXIT_FAILURE;
    }

    // Set the filter
    struct bpf_program filter;
    if (pcap_compile(handle, &filter, "tcp", 0, 0) == -1) {
        fprintf(stderr, "Error compiling the filter\n");
        return EXIT_FAILURE;
    }
    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "Error setting the filter\n");
        return EXIT_FAILURE;
    }

    // Capture packets
    pcap_loop(handle, -1, process_packet, NULL);

    // Close the network interface
    pcap_close(handle);

    return EXIT_SUCCESS;
}