//MISTRAL-7B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: post-apocalyptic
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define BUF_SIZE 1024
#define PKT_MAX 1000

char errbuf[PCAP_ERRBUF_SIZE];
char packet_data[PKT_MAX][BUF_SIZE];
int packet_count = 0;

void packet_handler(u_char *user, const struct pcap_pkthdr *header, const u_char *packet) {
    int len = header->len;

    if (len < 0) len = 0;

    if (len > BUF_SIZE) {
        printf("Packet size %d too big for buffer!\n", len);
        return;
    }

    memcpy(packet_data[packet_count], packet, len);
    packet_count++;

    if (packet_count >= PKT_MAX) {
        printf("Maximum number of packets reached!\n");
        pcap_breakloop(user);
    }
}

int main(int argc, char *argv[]) {
    char *dev;
    bpf_u_int32 net, mask;
    char filter_exp[] = "tcp port 80";
    pcap_t *handle;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s interface\n", argv[0]);
        exit(1);
    }

    dev = argv[1];

    handle = pcap_open_live(dev, BUF_SIZE, 1, 1000, errbuf);

    if (handle == NULL) {
        fprintf(stderr, "Unable to open device %s: %s\n", dev, errbuf);
        exit(1);
    }

    if (pcap_lookupnet(dev, &net, &mask, errbuf) < 0) {
        fprintf(stderr, "Unable to get network and netmask for device %s: %s\n", dev, errbuf);
        exit(1);
    }

    printf("Sniffing on %s...\n", dev);

    if (pcap_compile(handle, filter_exp, 0, 1, &net) < 0) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, filter_exp) < 0) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pcap_loop(handle, PKT_MAX, packet_handler, NULL);

    pcap_close(handle);

    printf("\n[Post-Apocalyptic Packet Sniffer]\n");
    printf("Collected %d packets.\n", packet_count);

    for (int i = 0; i < packet_count; i++) {
        printf("Packet %d:\n", i+1);
        printf("%s\n", packet_data[i]);
    }

    return 0;
}