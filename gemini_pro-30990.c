//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: paranoid
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PACKET_SIZE 65535

int main(int argc, char *argv[]) {
    // Check if the user has specified an interface to listen on
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    // Open the network interface for promiscuous mode packet capture
    char *device = argv[1];
    pcap_t *handle = pcap_open_live(device, MAX_PACKET_SIZE, 1, 1000, NULL);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device %s for capture: %s\n", device, pcap_geterr(handle));
        return 1;
    }

    // Define the callback function to handle incoming packets
    void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
        // Get the IP addresses of the source and destination hosts
        struct in_addr src_addr;
        struct in_addr dst_addr;
        memcpy(&src_addr, packet + 12, sizeof(src_addr));
        memcpy(&dst_addr, packet + 16, sizeof(dst_addr));

        // Get the port numbers of the source and destination ports
        uint16_t src_port = ntohs(*(uint16_t *)(packet + 20));
        uint16_t dst_port = ntohs(*(uint16_t *)(packet + 22));

        // Get the transport layer protocol (TCP or UDP)
        uint8_t protocol = *(packet + 9);

        // Print the packet information
        printf("Packet captured on %s\n", device);
        printf("Source IP: %s\n", inet_ntoa(src_addr));
        printf("Source port: %u\n", src_port);
        printf("Destination IP: %s\n", inet_ntoa(dst_addr));
        printf("Destination port: %u\n", dst_port);
        printf("Protocol: %s\n", protocol == 6 ? "TCP" : "UDP");
        printf("Packet length: %d\n", header->len);

        // Check if the packet matches any suspicious criteria
        if (src_port == 22 || dst_port == 22) {
            printf("Suspicious packet detected: SSH traffic\n");
        } else if (protocol == 17 && dst_port == 53) {
            printf("Suspicious packet detected: DNS query to a non-authoritative server\n");
        }

        // Print a newline to separate the packets
        printf("\n");
    }

    // Start the packet capture loop
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close the network interface
    pcap_close(handle);

    return 0;
}