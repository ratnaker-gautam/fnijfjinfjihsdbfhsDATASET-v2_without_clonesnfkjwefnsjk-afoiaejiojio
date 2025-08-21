//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <string.h>
#include <signal.h>

#define PROMISCUOUS 1
#define MAX_BUFFER_SIZE 65535

static volatile int keepRunning = 1;

void intHandler(int dummy) {
    keepRunning = 0;
}

void packetHandler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ipHeader = (struct ip *)(packet + 14); // Skip Ethernet header
    char srcAddr[INET_ADDRSTRLEN];
    char destAddr[INET_ADDRSTRLEN];

    inet_ntop(AF_INET, &(ipHeader->ip_src), srcAddr, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &(ipHeader->ip_dst), destAddr, INET_ADDRSTRLEN);

    printf("Packet captured:\n");
    printf("   Source IP: %s\n", srcAddr);
    printf("   Destination IP: %s\n", destAddr);
    printf("   Packet length: %d bytes\n", header->len);
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Set a signal handler for graceful exit
    signal(SIGINT, intHandler);

    // Open the device for capturing
    handle = pcap_open_live(dev, MAX_BUFFER_SIZE, PROMISCUOUS, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Cannot open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    printf("Listening on %s... Press Ctrl+C to stop.\n", dev);

    // Main loop to capture packets
    while (keepRunning) {
        pcap_dispatch(handle, 1, packetHandler, NULL);
    }

    // Close the pcap handle
    pcap_close(handle);
    printf("Packet capture stopped.\n");
    return EXIT_SUCCESS;
}