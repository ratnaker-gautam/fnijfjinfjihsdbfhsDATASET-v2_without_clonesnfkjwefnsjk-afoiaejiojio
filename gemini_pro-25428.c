//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <pcap.h>

void print_usage(char *argv[]) {
    printf("Usage: %s <interface>\n", argv[0]);
    printf("Example: %s wlan0\n", argv[0]);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv);
        return EXIT_FAILURE;
    }

    char *interface = argv[1];

    char error_buffer[PCAP_ERRBUF_SIZE];
    pcap_t *handle = pcap_open_live(interface, 65535, 1, 1000, error_buffer);
    if (handle == NULL) {
        fprintf(stderr, "pcap_open_live(): %s\n", error_buffer);
        return EXIT_FAILURE;
    }

    pcap_dumper_t *dumper = pcap_dump_open(handle, "scan.pcap");
    if (dumper == NULL) {
        fprintf(stderr, "pcap_dump_open(): %s\n", pcap_geterr(handle));
        pcap_close(handle);
        return EXIT_FAILURE;
    }

    struct bpf_program filter;
    if (pcap_compile(handle, &filter, "type mgt subtype probe-req", 1, 0) == -1) {
        fprintf(stderr, "pcap_compile(): %s\n", pcap_geterr(handle));
        pcap_close(handle);
        pcap_dump_close(dumper);
        return EXIT_FAILURE;
    }

    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "pcap_setfilter(): %s\n", pcap_geterr(handle));
        pcap_close(handle);
        pcap_dump_close(dumper);
        return EXIT_FAILURE;
    }

    pcap_loop(handle, -1, pcap_dump, (u_char *)dumper);

    pcap_dump_close(dumper);
    pcap_close(handle);

    return EXIT_SUCCESS;
}