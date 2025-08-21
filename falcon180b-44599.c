//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: complete
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PKT_SIZE 65535
#define SNAPLEN 65535

char errbuf[PCAP_ERRBUF_SIZE];

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet captured:\n");
    printf("Length: %d\n", header->len);
    printf("Data: ");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

int main() {
    char *dev = "eth0";
    char filter_exp[] = "tcp port 80";
    pcap_t *handle;
    char *err;
    struct bpf_program fp;

    // Open the device for capturing
    handle = pcap_open_live(dev, SNAPLEN, 1, 100, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening %s: %s\n", dev, errbuf);
        exit(1);
    }

    // Compile the filter expression
    if (pcap_compile(handle, &fp, filter_exp, 0, 0) == -1) {
        fprintf(stderr, "Error compiling filter expression: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set the filter expression
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Error setting filter expression: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Start capturing packets
    pcap_loop(handle, -1, packet_handler, NULL);

    // Close the device
    pcap_close(handle);
    return 0;
}