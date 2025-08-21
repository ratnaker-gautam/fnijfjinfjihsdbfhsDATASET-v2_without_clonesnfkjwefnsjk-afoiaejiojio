//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: standalone
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_SNAPLEN 65535
#define MAX_PACKETS 1000

typedef struct {
    u_char *data;
    int len;
} Packet;

Packet *packets = NULL;
int num_packets = 0;

void add_packet(u_char *data, int len) {
    if (num_packets >= MAX_PACKETS) {
        printf("Error: Packet buffer full\n");
        return;
    }
    packets = realloc(packets, sizeof(Packet) * ++num_packets);
    packets[num_packets - 1].data = malloc(len);
    packets[num_packets - 1].len = len;
    memcpy(packets[num_packets - 1].data, data, len);
}

void print_packets() {
    for (int i = 0; i < num_packets; i++) {
        printf("Packet %d:\n", i);
        for (int j = 0; j < packets[i].len; j++) {
            printf("%02X ", packets[i].data[j]);
        }
        printf("\n");
    }
}

void pcap_callback(u_char *data, struct pcap_pkthdr *header, void *userdata) {
    add_packet(data, header->len);
}

int main(int argc, char *argv[]) {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    pcap_dumper_t *dumpfile;

    if (argc > 1) {
        dev = argv[1];
    }

    handle = pcap_open_live(dev, MAX_SNAPLEN, 1, 0, errbuf);
    if (handle == NULL) {
        printf("Error: %s\n", errbuf);
        return 1;
    }

    printf("Capturing on %s...\n", dev);

    dumpfile = pcap_dump_open(handle, "captured_packets.pcap");
    if (dumpfile == NULL) {
        printf("Error: Could not open dump file\n");
        return 1;
    }

    pcap_loop(handle, -1, pcap_callback, NULL);

    pcap_dump_close(dumpfile);
    pcap_close(handle);

    printf("Done capturing.\n");
    print_packets();

    for (int i = 0; i < num_packets; i++) {
        free(packets[i].data);
    }
    free(packets);

    return 0;
}