//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <pcap.h>
#include <signal.h>
#include <unistd.h>

pcap_t *handle;
char errbuf[PCAP_ERRBUF_SIZE];
char filter_expr[100] = "tcp";
int count = 0;

void got_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    count++;
    if (count == 1000) {
        printf("1000 packets received, exiting...\n");
        pcap_breakloop(handle);
    }
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    char dev[100] = "eth0";
    pcap_t *handle;
    struct bpf_program fp;
    char filter_expr[100] = "tcp";

    handle = pcap_open_live(dev, 65535, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error opening device: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &fp, filter_expr, 0, 0)!= 0) {
        printf("Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &fp)!= 0) {
        printf("Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    printf("Sniffing on interface %s...\n", dev);
    pcap_loop(handle, -1, got_packet, NULL);

    pcap_freecode(&fp);
    pcap_close(handle);
    return 0;
}