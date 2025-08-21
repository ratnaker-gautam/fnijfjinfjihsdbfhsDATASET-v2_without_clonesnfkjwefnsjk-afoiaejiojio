//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: beginner-friendly
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PACKET_SIZE 65535

// Function to print packet data in hex format
void print_packet_data(u_char *data, int len) {
    int i, j;

    for (i = 0; i < len; i++) {
        if (i % 16 == 0) {
            printf("\n%04x ", i);
        }
        printf("%02x ", data[i]);
        if (i % 16 == 15) {
            printf("\n");
        }
    }
}

// Function to process each packet and print its data
void packet_handler(u_char *data, const struct pcap_pkthdr *header, const u_char *packet) {
    print_packet_data(data, header->caplen);
}

// Function to handle errors and exit gracefully
void handle_error(char *error) {
    printf("Error: %s\n", error);
    exit(1);
}

// Main function
int main(int argc, char *argv[]) {
    char *dev = NULL;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program filter;
    char filter_exp[100] = "tcp";

    // Check if correct number of arguments are provided
    if (argc!= 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        exit(1);
    }

    // Set the device name
    dev = argv[1];

    // Open the device for capturing
    handle = pcap_open_live(dev, BUFSIZ, 1, 0, errbuf);
    if (handle == NULL) {
        handle_error(errbuf);
    }

    // Compile the filter expression
    if (pcap_compile(handle, &filter, filter_exp, 0, 0) == -1) {
        handle_error(pcap_geterr(handle));
    }

    // Set the filter
    if (pcap_setfilter(handle, &filter) == -1) {
        handle_error(pcap_geterr(handle));
    }

    // Loop to capture packets
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close the device
    pcap_close(handle);

    return 0;
}