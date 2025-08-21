//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_SNAPLEN 65535
#define MAX_PACKETS 1000

struct packet_info {
    u_char *data;
    int len;
};

pcap_t *handle;
char *dev;
char errbuf[PCAP_ERRBUF_SIZE];

void *packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct packet_info *packet_info = (struct packet_info *) args;

    if (packet_info->len < header->caplen) {
        printf("Packet truncated!\n");
        return;
    }

    memcpy(packet_info->data, packet, header->caplen);
    packet_info->len = header->caplen;
}

int main() {
    int i;
    pthread_t thread_id[MAX_PACKETS];
    struct packet_info packet_info[MAX_PACKETS];

    printf("Enter the network interface to capture packets: ");
    scanf("%s", dev);

    handle = pcap_open_live(dev, BUFSIZ, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening %s: %s\n", dev, errbuf);
        exit(1);
    }

    for (i = 0; i < MAX_PACKETS; i++) {
        packet_info[i].data = (u_char *) malloc(MAX_SNAPLEN);
        packet_info[i].len = 0;

        pthread_create(&thread_id[i], NULL, (void *) packet_handler, (void *) &packet_info[i]);
    }

    pcap_loop(handle, -1, (pcap_handler) packet_handler, NULL);

    for (i = 0; i < MAX_PACKETS; i++) {
        pthread_join(thread_id[i], NULL);
    }

    pcap_close(handle);

    return 0;
}