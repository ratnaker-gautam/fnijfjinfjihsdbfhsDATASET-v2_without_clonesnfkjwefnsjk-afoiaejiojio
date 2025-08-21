//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <pcap.h>

#define MAX_PKT_SIZE 65535
#define MAX_PKT_COUNT 1000

struct packet_info {
    u_char *data;
    int size;
    pthread_mutex_t mutex;
};

void *packet_handler(void *arg) {
    struct packet_info *info = (struct packet_info *) arg;
    pthread_mutex_lock(&info->mutex);
    printf("Packet received: ");
    for (int i = 0; i < info->size; i++) {
        printf("%02x ", info->data[i]);
    }
    printf("\n");
    pthread_mutex_unlock(&info->mutex);
}

int main() {
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program filter;
    char filter_str[] = "tcp or udp";
    int optimize = 1;
    int net = 0;
    int mask = 0xff;
    struct packet_info packet_info;

    handle = pcap_open_live("eth0", 65535, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening interface: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(handle, &filter, filter_str, 1, mask)!= 0) {
        fprintf(stderr, "Error compiling filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    if (pcap_setfilter(handle, &filter)!= 0) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(handle));
        exit(1);
    }

    pthread_mutex_init(&packet_info.mutex, NULL);
    packet_info.data = (u_char *) malloc(MAX_PKT_SIZE);
    packet_info.size = 0;

    pcap_loop(handle, -1, packet_handler, &packet_info);

    pcap_freecode(&filter);
    pcap_close(handle);
    free(packet_info.data);
    pthread_mutex_destroy(&packet_info.mutex);

    return 0;
}