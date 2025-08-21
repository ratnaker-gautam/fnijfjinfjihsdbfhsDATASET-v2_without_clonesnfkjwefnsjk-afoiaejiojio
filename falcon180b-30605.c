//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: romantic
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_PACKET_SIZE 65535
#define MAX_DEVICES 10

char *devs[MAX_DEVICES];
int num_devs;

void usage() {
    printf("Usage:./pcap_capturer <device>\n");
    exit(1);
}

void handle_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Packet received on %s:\n", devs[0]);
    printf("Length: %d\n", header->len);
    printf("Data: ");
    for (int i = 0; i < header->len; i++) {
        printf("%02x ", packet[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        usage();
    }

    devs[0] = argv[1];
    num_devs = 1;

    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];
    handle = pcap_open_live(devs[0], MAX_PACKET_SIZE, 1, 0, errbuf);

    if (handle == NULL) {
        printf("Error opening device: %s\n", errbuf);
        return 1;
    }

    pcap_loop(handle, -1, handle_packet, NULL);

    pcap_close(handle);

    return 0;
}