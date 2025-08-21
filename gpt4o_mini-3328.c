//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: protected
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>

#define SNAP_LEN 1518 // Define the maximum number of bytes to capture
#define FILTER_EXP "tcp" // Define a filter expression to capture TCP packets

volatile int keep_running = 1;

void stop_capture(int signo) {
    keep_running = 0;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet captured: length: %d bytes\n", header->len);
    // Here you can add more processing such as printing headers or packet info
}

int main(int argc, char *argv[]) {
    char *dev;                 // Device to capture from
    char errbuf[PCAP_ERRBUF_SIZE]; // Error buffer
    pcap_t *handle;           // Packet capture handle
    struct bpf_program fp;    // Compiled filter program 
    char *filter = FILTER_EXP; // Filter expression
    bpf_u_int32 mask;         // Netmask of the device
    bpf_u_int32 net;          // IP of the device

    // Set up signal handler for graceful exit
    signal(SIGINT, stop_capture);
    
    // Find a suitable device to capture packets from
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Couldn't find default device: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    // Get the network address and the netmask for the device
    if (pcap_lookupnet(dev, &net, &mask, errbuf) == -1) {
        fprintf(stderr, "Couldn't get netmask for device %s: %s\n", dev, errbuf);
        net = 0;
        mask = 0;
    }

    // Open the capture device
    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Couldn't open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Compile the filter expression
    if (pcap_compile(handle, &fp, filter, 0, net) == -1) {
        fprintf(stderr, "Couldn't parse filter %s: %s\n", filter, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Set the filter for the capture session
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Couldn't install filter %s: %s\n", filter, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Free the compiled filter
    pcap_freecode(&fp);

    printf("Starting packet capture on %s...\n", dev);
    while (keep_running) {
        // Capture packets
        pcap_loop(handle, 10, packet_handler, NULL);
    }

    // Close the capture session
    pcap_close(handle);
    printf("Packet capture stopped. Exiting...\n");
    return EXIT_SUCCESS;
}