//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pcap.h>

#define TRUE 1
#define FALSE 0
#define MAX_PKT_SIZE 1024
#define SNAPLEN 65535
#define FILTER_STR "tcp"

struct packet_data {
    u_char *packet;
    int size;
};

pcap_t *pcap_handle;
char *dev_name;
char errbuf[PCAP_ERRBUF_SIZE];
struct bpf_program filter;

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct packet_data *pkt_data = (struct packet_data *) args;
    pkt_data->packet = (u_char *) malloc(header->caplen);
    pkt_data->size = header->caplen;
    memcpy(pkt_data->packet, packet, header->caplen);
}

int main() {
    char *filter_exp = FILTER_STR;
    dev_name = "eth0";

    pcap_handle = pcap_open_live(dev_name, SNAPLEN, 1, 0, errbuf);
    if (pcap_handle == NULL) {
        printf("Error opening network device: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(pcap_handle, &filter, filter_exp, 0, PCAP_NETMASK_UNKNOWN) == -1) {
        printf("Error compiling filter expression: %s\n", pcap_geterr(pcap_handle));
        exit(1);
    }

    if (pcap_setfilter(pcap_handle, &filter) == -1) {
        printf("Error setting filter: %s\n", pcap_geterr(pcap_handle));
        exit(1);
    }

    struct packet_data pkt_data;
    pkt_data.packet = NULL;
    pkt_data.size = 0;

    while (TRUE) {
        int ret = pcap_loop(pcap_handle, 0, process_packet, &pkt_data);
        if (ret == -1) {
            printf("Error capturing packets: %s\n", pcap_geterr(pcap_handle));
            exit(1);
        } else if (ret == 0) {
            printf("Exiting capture loop...\n");
            break;
        }
    }

    pcap_close(pcap_handle);
    exit(0);
}