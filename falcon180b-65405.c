//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_DATA_LEN 2048
#define MAX_PACKET_LEN 65535
#define MAX_FILTER_LEN 100

char errbuf[PCAP_ERRBUF_SIZE];

void print_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet)
{
    printf("Packet length: %d\n", header->len);
    printf("Data:");
    for (int i = 0; i < header->len; i++)
    {
        printf(" %02X", packet[i]);
    }
    printf("\n");
}

int packet_filter(u_char *user, const struct pcap_pkthdr *header, const u_char *packet)
{
    char filter_str[MAX_FILTER_LEN];
    sprintf(filter_str, "tcp and src %s", user);
    struct bpf_program filter;
    pcap_compile(user, &filter, filter_str, 1, 0);
    pcap_setfilter(user, &filter);
    return 1;
}

int main(int argc, char *argv[])
{
    if (argc!= 2)
    {
        printf("Usage: %s <network interface>\n", argv[0]);
        return 1;
    }

    char *dev = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];

    pcap_t *handle;
    handle = pcap_open_live(dev, MAX_PACKET_LEN, 1, 1000, errbuf);
    if (handle == NULL)
    {
        printf("Error: %s\n", errbuf);
        return 1;
    }

    printf("Listening on %s\n", dev);

    pcap_loop(handle, -1, print_packet, NULL);

    pcap_close(handle);
    return 0;
}