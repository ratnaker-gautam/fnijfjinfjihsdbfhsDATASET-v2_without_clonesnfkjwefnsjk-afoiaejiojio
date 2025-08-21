//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: calm
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <signal.h>

struct packet_stats {
    uint64_t packets_received;
    uint64_t packets_dropped;
    uint64_t bytes_received;
};

static struct packet_stats stats;

void signal_handler(int signal) {
    printf("\nReceived %lu packets, dropped %lu packets, received %lu bytes\n",
        stats.packets_received, stats.packets_dropped, stats.bytes_received);
    exit(0);
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    stats.packets_received++;
    stats.bytes_received += header->caplen;
}

int main() {
    char *device;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program fp;
    char filter_exp[] = "";

    device = pcap_lookupdev(errbuf);
    if (device == NULL) {
        fprintf(stderr, "pcap_lookupdev: %s\n", errbuf);
        return 1;
    }

    handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "pcap_open_live: %s\n", errbuf);
        return 1;
    }

    if (pcap_compile(handle, &fp, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        fprintf(stderr, "pcap_compile: %s\n", pcap_geterr(handle));
        return 1;
    }

    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "pcap_setfilter: %s\n", pcap_geterr(handle));
        return 1;
    }

    signal(SIGINT, signal_handler);

    while (1) {
        pcap_dispatch(handle, -1, packet_handler, NULL);
    }

    pcap_close(handle);
    return 0;
}