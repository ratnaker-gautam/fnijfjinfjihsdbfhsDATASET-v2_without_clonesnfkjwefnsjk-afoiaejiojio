//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: innovative
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <time.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

/* Capture packet callback function */
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct ip *ip_hdr = (struct ip *)(packet + 14); // Skip Ethernet header (14 bytes)
    char src_ip[INET_ADDRSTRLEN];
    char dst_ip[INET_ADDRSTRLEN];

    // Convert IP addresses from binary to string
    inet_ntop(AF_INET, &ip_hdr->ip_src, src_ip, INET_ADDRSTRLEN);
    inet_ntop(AF_INET, &ip_hdr->ip_dst, dst_ip, INET_ADDRSTRLEN);

    // Print packet details
    printf("Time: %s", ctime((const time_t *)&header->ts.tv_sec));
    printf("Packet Length: %d bytes\n", header->len);
    printf("Source IP: %s\n", src_ip);
    printf("Destination IP: %s\n", dst_ip);
    printf("=========================================\n");
}

/* Setup pcap to capture packets */
void start_capture(const char *interface) {
    char error_buffer[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Open the device for capturing
    handle = pcap_open_live(interface, BUFSIZ, 1, 1000, error_buffer);
    if (handle == NULL) {
        fprintf(stderr, "Unable to open device %s: %s\n", interface, error_buffer);
        return;
    }

    printf("Capturing packets on interface: %s\n\n", interface);
    
    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Close the pcap handle
    pcap_close(handle);
}

/* Program entry point */
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    // Start the packet capture
    start_capture(argv[1]);
    
    return 0;
}