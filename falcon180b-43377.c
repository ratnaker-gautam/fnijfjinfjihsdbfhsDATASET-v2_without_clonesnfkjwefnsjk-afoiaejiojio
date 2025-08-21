//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_SNAPLEN 65535
#define MAX_PKTS 1000

pcap_t *handle;
char errbuf[PCAP_ERRBUF_SIZE];

void packet_handler(u_char *user, const struct pcap_pkthdr *h, const u_char *sp) {
    printf("Packet received: %d bytes\n", h->caplen);
}

int main() {
    char *dev = "eth0"; // or any other network interface
    char filter_exp[] = "tcp and port 80"; // filter for HTTP traffic
    int res;
    pcap_t *pcap;
    struct bpf_program fp;
    char *pcap_filter = (char *) filter_exp;

    // Open the session in promiscuous mode
    handle = pcap_open_live(dev, MAX_SNAPLEN, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error: %s\n", errbuf);
        exit(1);
    }

    // Compile the filter expression
    res = pcap_compile(handle, &fp, pcap_filter, 0, 0);
    if (res == -1) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Set the filter
    res = pcap_setfilter(handle, &fp);
    if (res == -1) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Start capturing packets
    res = pcap_loop(handle, -1, packet_handler, NULL);
    if (res == -1) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    // Close the session
    pcap_freecode(&fp);
    pcap_close(handle);

    return 0;
}