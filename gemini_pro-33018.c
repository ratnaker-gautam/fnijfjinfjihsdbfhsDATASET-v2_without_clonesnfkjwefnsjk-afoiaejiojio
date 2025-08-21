//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: Ada Lovelace
// Ada Lovelace Style Network Packet Monitoring Program

#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>

// Print packet information
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet length: %d\n", header->len);
    printf("Number of bytes captured: %d\n", header->caplen);
    printf("Packet data:\n");
    for (int i = 0; i < header->caplen; i++) {
        printf("%02x ", packet[i]);
    }
    printf("\n\n");
}

int main(int argc, char **argv) {
    // Check for correct usage
    if (argc < 2) {
        printf("Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    // Open the network interface
    char *interface = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle = pcap_open_live(interface, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        printf("Unable to open interface %s: %s\n", interface, errbuf);
        return 1;
    }

    // Set the filter
    struct bpf_program fp;
    if (pcap_compile(handle, &fp, "tcp", 0, 0) < 0) {
        printf("Unable to compile filter\n");
        return 1;
    }
    if (pcap_setfilter(handle, &fp) < 0) {
        printf("Unable to set filter\n");
        return 1;
    }

    // Start capturing packets
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close the interface
    pcap_close(handle);

    return 0;
}