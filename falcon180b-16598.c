//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define TRUE 1
#define FALSE 0
#define SNAPLEN 65535
#define BUFSIZ 1024

pcap_t *handle;
char errbuf[PCAP_ERRBUF_SIZE];

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Received a packet with length %d\n", header->len);
    printf("Data: ");
    for (int i = 0; i < header->len; i++) {
        printf("%02X ", (unsigned char) packet[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    char *dev;
    char filter_str[100];
    struct bpf_program fp;

    if (argc < 2) {
        printf("Usage: %s <device>\n", argv[0]);
        exit(1);
    }

    dev = argv[1];

    /* Open the session */
    handle = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);

    if (handle == NULL) {
        printf("Error: %s\n", errbuf);
        exit(1);
    }

    /* Compile the filter expression */
    sprintf(filter_str, "tcp or udp");

    /* Set the filter */
    if (pcap_compile(handle, &fp, filter_str, 1, 0) == -1) {
        printf("Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    /* Apply the filter */
    if (pcap_setfilter(handle, &fp) == -1) {
        printf("Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    /* Start capturing packets */
    if (pcap_loop(handle, -1, process_packet, NULL) == -1) {
        printf("Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    return 0;
}