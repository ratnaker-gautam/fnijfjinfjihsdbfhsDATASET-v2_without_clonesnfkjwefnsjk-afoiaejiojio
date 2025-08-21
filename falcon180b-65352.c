//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <errno.h>
#include <unistd.h>
#include <sys/time.h>

#define MAX_PACKET_SIZE 65535
#define MAX_PACKET_COUNT 100

typedef struct packet_info {
    struct timeval timestamp;
    int size;
    char *data;
} PacketInfo;

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    PacketInfo *info = (PacketInfo *)args;
    info->timestamp = header->ts;
    info->size = header->len;
    info->data = (char *)malloc(header->len);
    memcpy(info->data, packet, header->len);
}

int main() {
    char *dev = "eth0";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    pcap_dumper_t *dumper;
    PacketInfo packets[MAX_PACKET_COUNT];
    int count = 0;
    int max_count = MAX_PACKET_COUNT;
    int max_size = MAX_PACKET_SIZE;

    handle = pcap_open_live(dev, 65535, 0, 0, errbuf);
    if (handle == NULL) {
        printf("Error opening capture device: %s\n", errbuf);
        return 1;
    }

    dumper = pcap_dump_open(handle, "packet_dump.pcap");
    if (dumper == NULL) {
        printf("Error opening dump file: %s\n", pcap_geterr(handle));
        return 1;
    }

    pcap_loop(handle, 0, packet_handler, (u_char *)&packets[0]);

    pcap_dump_close(dumper);
    pcap_close(handle);

    printf("Captured %d packets:\n", count);
    for (int i = 0; i < count; i++) {
        printf("Packet %d:\n", i);
        printf("Timestamp: %ld.%06ld\n", packets[i].timestamp.tv_sec, packets[i].timestamp.tv_usec);
        printf("Size: %d\n", packets[i].size);
        printf("Data:\n");
        for (int j = 0; j < packets[i].size; j++) {
            printf("%02x ", packets[i].data[j]);
        }
        printf("\n\n");
    }

    return 0;
}