//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: puzzling
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 1024
#define TRUE 1
#define FALSE 0

typedef struct {
    u_char *data;
    int len;
} packet_t;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    packet_t *packet_data = (packet_t *) args;
    packet_data->data = (u_char *) malloc(header->caplen);
    packet_data->len = header->caplen;
    memcpy(packet_data->data, packet, header->caplen);
}

int main(int argc, char **argv) {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_str[100] = "tcp and port 80";
    struct bpf_program filter;
    packet_t packet_data;
    int res = 0;

    handle = pcap_open_live("eth0", BUF_SIZE, TRUE, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error: %s\n", errbuf);
        exit(1);
    }

    res = pcap_compile(handle, &filter, filter_str, 0, 0);
    if (res == -1) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    res = pcap_setfilter(handle, &filter);
    if (res == -1) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
        exit(1);
    }

    while (TRUE) {
        res = pcap_dispatch(handle, 1, process_packet, &packet_data);
        if (res == -1) {
            if (pcap_geterr(handle) == PCAP_ERROR_BREAK) {
                fprintf(stdout, "Capturing stopped.\n");
                break;
            } else {
                fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
                exit(1);
            }
        } else if (res == 0) {
            /* Timeout elapsed */
        } else {
            /* Packet captured */
            printf("Packet captured:\n");
            printf("Data: %s\n", packet_data.data);
            printf("Length: %d\n\n", packet_data.len);
        }
    }

    pcap_freecode(&filter);
    pcap_close(handle);

    return 0;
}