//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: mind-bending
#include <stdio.h>
#include <pcap/pcap.h>

void main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_exp[] = "tcp";
    struct bpf_program fp;
    pcap_dumper_t *dumper;

    handle = pcap_open_live("eth0", 65535, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Couldn't open device: %s\n", errbuf);
        return;
    }

    if (pcap_compile(handle, &fp, filter_exp, 0, 0) == -1) {
        fprintf(stderr, "Couldn't parse filter: %s\n", pcap_geterr(handle));
        return;
    }

    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Couldn't install filter: %s\n", pcap_geterr(handle));
        return;
    }

    dumper = pcap_dump_open(handle, "test.pcap");
    if (dumper == NULL) {
        fprintf(stderr, "Couldn't open dump file: %s\n", pcap_geterr(handle));
        return;
    }

    while (1) {
        struct pcap_pkthdr *header;
        const u_char *packet;
        int res;

        res = pcap_next_ex(handle, &header, &packet);
        if (res == 0) {
            continue;
        } else if (res == -1) {
            fprintf(stderr, "Error reading packet: %s\n", pcap_geterr(handle));
            break;
        }

        pcap_dump((unsigned char *)dumper, header, packet);
    }

    pcap_close(handle);
    pcap_dump_close(dumper);
}