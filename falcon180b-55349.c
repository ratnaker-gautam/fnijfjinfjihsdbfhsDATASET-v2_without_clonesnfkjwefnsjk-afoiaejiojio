//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <errno.h>

#define MAX_SNAPLEN 65535
#define MAX_PACKETS 1000

char *dev = "eth0";
char errbuf[PCAP_ERRBUF_SIZE];
pcap_t *handle;

/* Callback function to be called for each packet */
void packet_handler(u_char *user, const struct pcap_pkthdr *h, const u_char *sp) {
    printf("Packet captured:\n");
    printf("Length: %d\n", h->len);
    printf("Data: ");
    for (int i = 0; i < h->len; i++) {
        printf("%02x ", sp[i]);
    }
    printf("\n");
}

int main() {
    char filter_expr[50];
    pcap_t *pcap_handle;
    char *devname;
    int i, j;
    struct bpf_program fp;
    bpf_u_int32 mask;
    bpf_u_int32 net;
    int optimize = 1;
    int netmask = 0xffffff00;
    int ret;

    /* Retrieve the device name */
    if (pcap_lookupnet(dev, &net, &mask, errbuf) == -1) {
        fprintf(stderr, "Error looking up network for device %s: %s\n", dev, errbuf);
        exit(1);
    }

    /* Open the session */
    pcap_handle = pcap_open_live(dev, MAX_SNAPLEN, 1, 0, errbuf);
    if (pcap_handle == NULL) {
        fprintf(stderr, "Error opening session: %s\n", errbuf);
        exit(1);
    }

    /* Compile and set the filter */
    sprintf(filter_expr, "tcp port 80");
    if (pcap_compile(pcap_handle, &fp, filter_expr, 1, netmask) == -1) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(pcap_handle));
        exit(1);
    }
    if (pcap_setfilter(pcap_handle, &fp) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(pcap_handle));
        exit(1);
    }

    /* Start capturing packets */
    pcap_loop(pcap_handle, -1, packet_handler, NULL);

    /* Clean up */
    pcap_freecode(&fp);
    pcap_close(pcap_handle);

    return 0;
}