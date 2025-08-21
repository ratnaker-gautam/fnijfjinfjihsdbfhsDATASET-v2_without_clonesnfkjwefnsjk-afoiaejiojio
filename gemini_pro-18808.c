//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: detailed
#include <stdio.h>
#include <pcap.h>
#include <unistd.h>
#include <stdlib.h>

typedef struct {
    char *device;
    char *filter;
    int timeout;
} CaptureOptions;

void print_usage() {
    printf("Usage: packet_capturer [options]\n");
    printf("Options:\n");
    printf("  -d <device>       Interface to capture packets from (default: eth0)\n");
    printf("  -f <filter>       BPF filter to apply to captured packets (default: none)\n");
    printf("  -t <timeout>      Timeout in seconds (default: 10)\n");
}

CaptureOptions parse_options(int argc, char *argv[]) {
    CaptureOptions options = {
        .device = "eth0",
        .filter = NULL,
        .timeout = 10,
    };

    int opt;
    while ((opt = getopt(argc, argv, "d:f:t:")) != -1) {
        switch (opt) {
            case 'd':
                options.device = optarg;
                break;
            case 'f':
                options.filter = optarg;
                break;
            case 't':
                options.timeout = atoi(optarg);
                break;
            default:
                print_usage();
                exit(1);
        }
    }

    return options;
}

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *data) {
    printf("Received packet of length %d\n", header->len);
    printf("  Timestamp: %s\n", ctime((const time_t *)&header->ts.tv_sec));
    printf("  Capture length: %d\n", header->caplen);
    printf("  Data:\n");
    for (int i = 0; i < header->caplen; i++) {
        printf("    %02x ", data[i]);
        if ((i + 1) % 16 == 0) {
            printf("\n");
        }
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    CaptureOptions options = parse_options(argc, argv);

    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *pcap = pcap_open_live(options.device, BUFSIZ, 1, options.timeout, errbuf);
    if (pcap == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    if (options.filter != NULL) {
        struct bpf_program fp;
        if (pcap_compile(pcap, &fp, options.filter, 1, 0) == -1) {
            fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(pcap));
            exit(1);
        }
        if (pcap_setfilter(pcap, &fp) == -1) {
            fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(pcap));
            exit(1);
        }
    }

    pcap_loop(pcap, -1, packet_handler, NULL);

    pcap_close(pcap);

    return 0;
}