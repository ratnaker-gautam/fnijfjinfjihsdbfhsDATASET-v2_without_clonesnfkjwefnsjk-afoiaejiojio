//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: excited
#include <stdio.h>
#include <pcap.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX_DATA_SIZE 65535
#define MAX_FILENAME_SIZE 256

struct packet_info {
    u_char* data;
    int size;
};

void packet_handler(u_char* args, const struct pcap_pkthdr* header, const u_char* packet) {
    struct packet_info* packet_info = (struct packet_info*) args;

    if (header->caplen > MAX_DATA_SIZE) {
        fprintf(stderr, "Packet truncated!\n");
        return;
    }

    packet_info->data = malloc(header->caplen);
    memcpy(packet_info->data, packet, header->caplen);
    packet_info->size = header->caplen;
}

int main(int argc, char** argv) {
    if (argc!= 3) {
        fprintf(stderr, "Usage: %s <interface> <filter>\n", argv[0]);
        return 1;
    }

    char* dev = argv[1];
    char* filter_str = argv[2];
    char filter_program[MAX_FILENAME_SIZE];
    struct bpf_program filter;

    snprintf(filter_program, MAX_FILENAME_SIZE, "tcp and (%s)", filter_str);

    if (pcap_compile(dev, &filter, filter_program, 1, PCAP_NETMASK_UNKNOWN)!= 0) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(dev));
        return 1;
    }

    if (pcap_setfilter(dev, &filter)!= 0) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(dev));
        return 1;
    }

    pcap_loop(dev, -1, packet_handler, NULL);

    return 0;
}