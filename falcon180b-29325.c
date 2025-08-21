//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet received: %d bytes\n", header->len);
}

int main(int argc, char *argv[]) {
    char *dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    bpf_u_int32 net = 0xffffff00;
    bpf_u_int32 mask = 0xffffff00;
    int ret;

    if (argc!= 2) {
        printf("Usage: %s <network_device>\n", argv[0]);
        exit(1);
    }

    handle = pcap_open_live(dev, BUFSIZ, 1, 0, errbuf);

    if (handle == NULL) {
        printf("Error opening device: %s\n", errbuf);
        exit(1);
    }

    ret = pcap_compile(handle, &net, "ip", 0, mask);

    if (ret!= 0) {
        printf("Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    ret = pcap_setfilter(handle, &net);

    if (ret!= 0) {
        printf("Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    while (1) {
        ret = pcap_dispatch(handle, 1, process_packet, NULL);

        if (ret == -1) {
            printf("Error capturing packets: %s\n", pcap_geterr(handle));
            exit(1);
        }
    }

    pcap_close(handle);
    return 0;
}