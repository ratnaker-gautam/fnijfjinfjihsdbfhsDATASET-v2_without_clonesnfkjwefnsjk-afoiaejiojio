//Falcon-180B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pcap.h>
#include <pthread.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_SNAPLEN 65535
#define NUM_THREADS 4

pcap_t *handle;
char errbuf[PCAP_ERRBUF_SIZE];
char *dev;
pthread_mutex_t lock;

struct packet_info {
    u_char *data;
    int len;
    struct pcap_pkthdr header;
};

void *process_packet(void *arg) {
    struct packet_info *packet = (struct packet_info *) arg;
    printf("Thread %d received packet with length %d\n", pthread_self(), packet->header.len);
    printf("Packet contents: ");
    for (int i = 0; i < packet->header.len; i++) {
        printf("%02X ", packet->data[i]);
    }
    printf("\n");

    pthread_mutex_unlock(&lock);
    return NULL;
}

void capture_packets(pcap_t *handle) {
    pcap_loop(handle, -1, process_packet, NULL);
}

int main() {
    dev = pcap_lookupdev(errbuf);
    if (dev == NULL) {
        fprintf(stderr, "Error looking up device: %s\n", errbuf);
        exit(1);
    }

    handle = pcap_open_live(dev, MAX_SNAPLEN, 1, 0, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        exit(1);
    }

    printf("Device opened successfully\n");

    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, capture_packets, NULL);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    pcap_close(handle);

    printf("Program terminated successfully\n");

    return 0;
}