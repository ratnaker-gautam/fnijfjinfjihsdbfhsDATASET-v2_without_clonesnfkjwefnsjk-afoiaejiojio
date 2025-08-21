//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: careful
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

/* Callback function to process each packet */
void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    /* Extract packet metadata */
    int len = header->len;
    struct timeval ts = header->ts;

    /* Print packet timestamp */
    printf("%ld.%06ld: ", ts.tv_sec, ts.tv_usec);

    /* Parse packet data */
    int offset = 0;
    const u_char *data = packet;

    /* Print Ethernet header */
    printf("Ethernet: ");
    for (int i = 0; i < 6; i++) {
        printf("%02x", data[offset++]);
        if (i != 5) {
            printf(":");
        }
    }

    /* Check for IPv4 packet */
    if (data[offset + 12] == 0x08 && data[offset + 13] == 0x00) {
        printf(" IPv4: ");

        /* Print IPv4 header */
        offset += 14;
        printf("Src: %s, ", inet_ntoa(*(struct in_addr *)&data[offset]));
        offset += 4;
        printf("Dst: %s, ", inet_ntoa(*(struct in_addr *)&data[offset]));

        /* Check for TCP or UDP packet */
        switch (data[offset + 9]) {
            case 0x06:
                printf("TCP: ");
                break;
            case 0x11:
                printf("UDP: ");
                break;
            default:
                printf("Other: ");
                break;
        }

        /* Print TCP or UDP header */
        offset += offset + 20;
        printf("Src: %d, ", ntohs(*(unsigned short *)&data[offset]));
        offset += 2;
        printf("Dst: %d\n", ntohs(*(unsigned short *)&data[offset]));
    }
    printf("\n");
}

int main() {
    /* Open a network device for capturing packets */
    char *dev = pcap_lookupdev(NULL);
    if (dev == NULL) {
        fprintf(stderr, "Error: No network device found.\n");
        return 1;
    }

    /* Create a packet capture handle */
    pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 1000, NULL);
    if (handle == NULL) {
        fprintf(stderr, "Error: Unable to open network device for capturing.\n");
        return 2;
    }

    /* Set a filter to capture only TCP packets */
    struct bpf_program filter;
    if (pcap_compile(handle, &filter, "tcp", 1, 0) < 0) {
        fprintf(stderr, "Error: Unable to compile packet filter.\n");
        return 3;
    }
    if (pcap_setfilter(handle, &filter) < 0) {
        fprintf(stderr, "Error: Unable to set packet filter.\n");
        return 4;
    }

    /* Start capturing packets */
    pcap_loop(handle, -1, process_packet, NULL);

    /* Clean up */
    pcap_freecode(&filter);
    pcap_close(handle);

    return 0;
}