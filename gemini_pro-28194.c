//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pcap.h>

// Define the maximum size of a packet
#define MAX_PACKET_SIZE 65535

// Define the port number to listen on
#define PORT 80

// Define the number of packets to capture
#define NUM_PACKETS 100

// Function to handle incoming packets
void handle_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    // Get the source and destination IP addresses
    struct in_addr src_addr, dst_addr;
    memcpy(&src_addr, packet + 12, 4);
    memcpy(&dst_addr, packet + 16, 4);

    // Get the source and destination ports
    unsigned short src_port, dst_port;
    memcpy(&src_port, packet + 34, 2);
    memcpy(&dst_port, packet + 36, 2);

    // Print the packet information
    printf("Packet received from %s:%d to %s:%d\n", inet_ntoa(src_addr), ntohs(src_port), inet_ntoa(dst_addr), ntohs(dst_port));

    // Check if the packet is an HTTP request
    if (strstr((char *)packet, "HTTP/1.1") != NULL) {
        // Get the HTTP method
        char method[10];
        sscanf((char *)packet, "%s %s HTTP/1.1", method, args);

        // Get the HTTP request URI
        char uri[1024];
        sscanf((char *)packet, "%s %s HTTP/1.1", args, uri);

        // Print the HTTP request information
        printf("HTTP request: %s %s\n", method, uri);
    }
}

// Main function
int main() {
    // Open the network interface
    char *device = pcap_lookupdev(NULL);
    if (device == NULL) {
        fprintf(stderr, "Error: Could not find a suitable network interface\n");
        return EXIT_FAILURE;
    }

    // Create a packet capture handle
    pcap_t *handle = pcap_open_live(device, MAX_PACKET_SIZE, 1, 1000, NULL);
    if (handle == NULL) {
        fprintf(stderr, "Error: Could not open the network interface\n");
        return EXIT_FAILURE;
    }

    // Set the filter to capture only HTTP traffic
    char filter[] = "tcp port 80";
    if (pcap_setfilter(handle, filter) != 0) {
        fprintf(stderr, "Error: Could not set the filter\n");
        return EXIT_FAILURE;
    }

    // Start the packet capture loop
    pcap_loop(handle, NUM_PACKETS, handle_packet, NULL);

    // Close the packet capture handle
    pcap_close(handle);

    return EXIT_SUCCESS;
}