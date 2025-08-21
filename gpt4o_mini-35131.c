//GPT-4o-mini DATASET v1.0 Category: Packet Capturer with pcap library ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <time.h>
#include <arpa/inet.h>
#include <string.h>

#define MAX_BYTES_TO_PRINT 60

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];

    // Open the capture device
    pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Couldn't open device %s: %s\n", dev, errbuf);
        return EXIT_FAILURE;
    }

    // Set a filter for IP packets
    struct bpf_program filter;
    char filter_exp[] = "ip";
    if (pcap_compile(handle, &filter, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "Couldn't parse filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }
    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "Couldn't install filter %s: %s\n", filter_exp, pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    // Start capturing packets
    pcap_loop(handle, 0, packet_handler, NULL);

    // Cleanup
    pcap_freecode(&filter);
    pcap_close(handle);
    return EXIT_SUCCESS;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    // Print the packet timestamp
    struct tm *ltime;
    char timestr[16]; // Time string
    uint32_t timestamp = header->ts.tv_sec;
    ltime = localtime((const time_t *)&timestamp);
    strftime(timestr, sizeof(timestr), "%H:%M:%S", ltime);
    printf("Packet Capture Time: %s.%06ld\n", timestr, header->ts.tv_usec);
    
    // Print packet length
    printf("Packet Length: %d bytes\n", header->len);
    
    // Print first few bytes of the packet data
    printf("Packet Data:\n");
    for (int i = 0; i < header->len && i < MAX_BYTES_TO_PRINT; i++) {
        printf("%02x ", packet[i]);
        
        // Newline after every 16 bytes
        if ((i + 1) % 16 == 0) {
            printf("\n");
        }
    }
    printf("\n\n");
}