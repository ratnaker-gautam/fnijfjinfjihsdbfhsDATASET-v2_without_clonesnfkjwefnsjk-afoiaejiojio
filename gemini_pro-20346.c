//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: decentralized
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>
#include <time.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SNAPLEN 1518
#define PROMISCUOUS 1
#define TIMEOUT 1000

// The packet capture callback function.
void packet_handler(u_char *user, const struct pcap_pkthdr *header, const u_char *bytes) {
    // Get the timestamp of the packet.
    struct tm *local_time = localtime(&header->ts.tv_sec);

    // Print the timestamp and the packet length.
    printf("%02d:%02d:%02d.%06ld ", local_time->tm_hour, local_time->tm_min, local_time->tm_sec, header->ts.tv_usec);
    printf("Length: %d bytes\n", header->len);

    // Print the packet data.
    for (int i = 0; i < header->len; i++) {
        printf("%02x ", bytes[i]);
    }
    printf("\n");
}

int main(int argc, char **argv) {
    // Parse the command line arguments.
    char *interface = NULL;
    int opt;
    while ((opt = getopt(argc, argv, "i:")) != -1) {
        switch (opt) {
        case 'i':
            interface = optarg;
            break;
        default:
            fprintf(stderr, "Usage: %s -i <interface>\n", argv[0]);
            exit(EXIT_FAILURE);
        }
    }

    // Open the network interface for packet capture.
    pcap_t *handle = pcap_open_live(interface, SNAPLEN, PROMISCUOUS, TIMEOUT, NULL);
    if (handle == NULL) {
        fprintf(stderr, "Error opening the network interface: %s\n", pcap_geterr(handle));
        exit(EXIT_FAILURE);
    }

    // Set the packet capture filter.
    struct bpf_program filter;
    if (pcap_compile(handle, &filter, "tcp and port 80", 1, 0) == -1) {
        fprintf(stderr, "Error compiling the packet capture filter: %s\n", pcap_geterr(handle));
        exit(EXIT_FAILURE);
    }
    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "Error setting the packet capture filter: %s\n", pcap_geterr(handle));
        exit(EXIT_FAILURE);
    }

    // Start the packet capture loop.
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close the network interface.
    pcap_close(handle);

    return EXIT_SUCCESS;
}