//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <string.h>

#define MAX_DATA_LEN 1024
#define SNAPLEN 65535
#define TRUE 1
#define FALSE 0

typedef struct {
    u_char *data;
    int len;
} Payload;

void callback(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    Payload *payload = (Payload *) args;
    payload->data = (u_char *) malloc(header->len);
    payload->len = header->len;
    memcpy(payload->data, packet, header->len);
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    char filter_exp[] = "tcp";
    struct bpf_program fp;
    int net = 0, mask = 0, status = 0;
    char *dev = "eth0";
    Payload payload;

    handle = pcap_open_live(dev, SNAPLEN, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening adapter: %s\n", errbuf);
        exit(1);
    }

    status = pcap_compile(handle, &fp, filter_exp, 0, net);
    if (status == -1) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    status = pcap_setfilter(handle, &fp);
    if (status == -1) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pcap_loop(handle, -1, callback, (u_char *) &payload);

    return 0;
}