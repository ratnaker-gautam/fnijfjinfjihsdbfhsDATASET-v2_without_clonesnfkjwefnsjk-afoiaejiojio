//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: protected
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Maximum packet size
#define MAX_PACKET_SIZE 65535

// Callback function for pcap_loop()
void packet_handler(u_char *user, const struct pcap_pkthdr *header, const u_char *bytes) {
    // Get the interface name from the user argument
    char *interface = (char *)user;

    // Print the interface name, packet length, and timestamp
    printf("Interface: %s, Packet length: %d, Timestamp: %ld\n", interface, header->len, header->ts.tv_sec);

    // Print the packet data
    for (int i = 0; i < header->len; i++) {
        printf("%02x ", bytes[i]);
    }
    printf("\n\n");
}

int main(int argc, char **argv) {
    // Check if the user specified an interface
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Get the interface name
    char *interface = argv[1];

    // Open the interface for capturing packets
    pcap_t *handle = pcap_open_live(interface, MAX_PACKET_SIZE, 1, 1000, NULL);
    if (handle == NULL) {
        fprintf(stderr, "pcap_open_live() failed: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Set the filter expression
    struct bpf_program filter;
    if (pcap_compile(handle, &filter, "udp", 1, 0) != 0) {
        fprintf(stderr, "pcap_compile() failed: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }
    if (pcap_setfilter(handle, &filter) != 0) {
        fprintf(stderr, "pcap_setfilter() failed: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Start capturing packets
    if (pcap_loop(handle, -1, packet_handler, (u_char *)interface) != 0) {
        fprintf(stderr, "pcap_loop() failed: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Close the interface
    pcap_close(handle);

    return EXIT_SUCCESS;
}