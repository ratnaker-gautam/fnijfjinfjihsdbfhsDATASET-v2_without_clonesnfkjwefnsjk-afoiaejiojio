//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: accurate
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/ip.h>

#define SNAP_LEN 1518

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);
void print_ip_header(const u_char *packet);
void print_tcp_payload(const u_char *payload, int len);

int main(int argc, char *argv[]) {
    char *dev;                 // Device to capture from
    char errbuf[PCAP_ERRBUF_SIZE]; // Error handling
    pcap_t *handle;           // Handle for pcap
    struct bpf_program fp;    // Compiled filter
    char filter_exp[] = "ip"; // Filter expression
    bpf_u_int32 net;          // IP of the device

    // Get the device to capture from
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Couldn't find default device: %s\n", errbuf);
        return -1;
    }

    // Get the network number and mask for the device
    if (pcap_lookupnet(dev, &net, NULL, errbuf) == -1) {
        fprintf(stderr, "Couldn't get netmask for device %s: %s\n", dev, errbuf);
        net = 0;
    }

    // Open the device for capturing
    handle = pcap_open_live(dev, SNAP_LEN, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Couldn't open device %s: %s\n", dev, errbuf);
        return -1;
    }

    // Compile the filter expression
    if (pcap_compile(handle, &fp, filter_exp, 0, net) == -1) {
        fprintf(stderr, "Couldn't parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return -1;
    }

    // Set the filter on the device
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Couldn't install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return -1;
    }

    // Free the compiled filter
    pcap_freecode(&fp);

    // Start capturing packets
    printf("Listening on device %s...\n", dev);
    pcap_loop(handle, 10, packet_handler, NULL);

    // Close the pcap handle
    pcap_close(handle);
    return 0;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    const struct ip *ip_header;

    // Print packet length and capture time
    printf("Packet captured at %ld.%06ld, length: %d bytes\n", header->ts.tv_sec, header->ts.tv_usec, header->len);

    // Extract IP header from packet
    ip_header = (struct ip *)(packet + 14); // Skip Ethernet header (14 bytes)

    // Print source and destination IP addresses
    printf("Source IP: %s\n", inet_ntoa(ip_header->ip_src));
    printf("Destination IP: %s\n", inet_ntoa(ip_header->ip_dst));

    // Print TCP payload
    print_tcp_payload(packet + 14 + ip_header->ip_hl * 4, header->len - (14 + ip_header->ip_hl * 4));
}

void print_tcp_payload(const u_char *payload, int len) {
    printf("TCP Payload (%d bytes): ", len);
    for (int i = 0; i < len; i++) {
        printf("%02x ", payload[i]);
        if ((i + 1) % 16 == 0) {
            printf("\n");
        }
    }
    printf("\n");
}