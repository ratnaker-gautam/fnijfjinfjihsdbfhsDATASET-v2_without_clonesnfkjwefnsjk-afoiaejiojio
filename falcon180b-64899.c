//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <time.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pcap.h>

#define BUF_SIZE 1024
#define MAX_PKT_SIZE 65535

char *dev;
char *filter_exp;
pcap_t *adhandle;
pcap_dumper_t *dumpfile;
char errbuf[PCAP_ERRBUF_SIZE];
int dumper_flag = 0;

void packet_handler(u_char *arg, const struct pcap_pkthdr *pkthdr, const u_char *packet) {
    if (dumper_flag) {
        pcap_dump((u_char *)dumpfile, pkthdr, packet);
    } else {
        printf("Packet captured: %d bytes\n", pkthdr->len);
    }
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    int res;

    // Open the device for capturing
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Error: %s\n", errbuf);
        exit(1);
    }

    // Create the capture handle
    adhandle = pcap_open_live(dev, BUF_SIZE, 1, 0, errbuf);
    if (adhandle == NULL) {
        fprintf(stderr, "Error: %s\n", errbuf);
        exit(1);
    }

    // Compile the filter expression
    res = pcap_compile(adhandle, &filter_exp, "tcp", 1, 0);
    if (res!= 0) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(adhandle));
        exit(1);
    }

    // Set the filter
    res = pcap_setfilter(adhandle, &filter_exp);
    if (res!= 0) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(adhandle));
        exit(1);
    }

    // Start the capture loop
    printf("Capturing packets...\n");
    res = pcap_loop(adhandle, -1, packet_handler, (u_char *)dumpfile);
    if (res!= 0) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(adhandle));
        exit(1);
    }

    return 0;
}