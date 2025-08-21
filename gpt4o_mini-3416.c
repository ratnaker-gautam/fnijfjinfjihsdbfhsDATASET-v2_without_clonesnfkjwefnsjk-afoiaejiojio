//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_PACKET_SIZE 65536

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct tm *ltime;
    char timestr[16];
    
    // Convert the time to a readable format
    ltime = localtime(&header->ts.tv_sec);
    strftime(timestr, sizeof(timestr), "%H:%M:%S", ltime);
    
    // Print the timestamp and packet size
    printf("%s.%.6d len: %d ", timestr, (int) header->ts.tv_usec, header->len);
    
    // Print a part of the packet in hexadecimal format
    for (int i = 0; i < header->len; i++) {
        printf("%02x ", packet[i]);
        if (i == 15) {
            printf("... ");
            break;
        }
    }
    printf("\n");
}

void start_packet_sniffer(const char *device) {
    char errbuf[PCAP_ERRBUF_SIZE];
    
    // Open the capture device
    pcap_t *handle = pcap_open_live(device, MAX_PACKET_SIZE, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Could not open device %s: %s\n", device, errbuf);
        exit(EXIT_FAILURE);
    }
    
    printf("Capturing packets on device: %s\n", device);
    
    // Start packet capture
    pcap_loop(handle, 0, packet_handler, NULL);
    
    // Cleanup
    pcap_close(handle);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <network-device>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *device = argv[1];
    
    // Start sniffing packets
    start_packet_sniffer(device);
    
    return 0;
}