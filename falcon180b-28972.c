//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: artistic
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0
#define SNAPLEN 65535
#define DATALEN 65535

char errbuf[PCAP_ERRBUF_SIZE];

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet received!\n");
}

int main() {
    char *dev = "eth0";
    char filter_exp[] = "tcp port 80";
    pcap_t *desc;
    char *err;
    struct bpf_program fp;
    int optimize = 1;
    int net = 0;
    int mask = 0xffffff00;
    int protocol = 0;

    memset(&errbuf, 0, PCAP_ERRBUF_SIZE);

    /* Open the session */
    desc = pcap_open_live(dev, SNAPLEN, 1, 1000, errbuf);

    if (desc == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    /* Compile and set the filter */
    if (pcap_compile(desc, &fp, filter_exp, 0, net) == -1) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(desc));
        exit(1);
    }

    if (pcap_setfilter(desc, &fp) == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(desc));
        exit(1);
    }

    /* Set the callback function */
    pcap_loop(desc, 0, process_packet, NULL);

    /* Close the session */
    pcap_close(desc);

    return 0;
}