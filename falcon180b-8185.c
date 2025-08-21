//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <errno.h>

#define MAX_PKT_SIZE 65535

// Callback function for packet processing
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Received packet with size %d\n", header->len);
}

// Main function
int main(int argc, char **argv) {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program fp;
    int net = 0, mask = 0xffffff;
    char filter_str[100] = "tcp and src 192.168.1.100";

    // Open the network device for capturing
    if ((handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf)) == NULL) {
        fprintf(stderr, "Error opening device %s: %s\n", dev, errbuf);
        exit(1);
    }

    // Compile the filter expression
    if (pcap_compile(handle, &fp, filter_str, 1, net) == -1) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set the filter for the capture session
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Start capturing packets
    if (pcap_loop(handle, -1, packet_handler, NULL) == -1) {
        fprintf(stderr, "Error capturing packets: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Close the capture session
    pcap_freecode(&fp);
    pcap_close(handle);

    return 0;
}