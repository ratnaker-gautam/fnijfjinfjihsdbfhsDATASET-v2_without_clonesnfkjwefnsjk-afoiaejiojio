//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: decentralized
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_PACKET_SIZE 1024

typedef struct packet_info {
    struct pcap_pkthdr header;
    u_char *data;
} packet_info;

typedef struct packet_queue {
    struct packet_info *packet;
    struct packet_queue *next;
} packet_queue;

static packet_queue *head = NULL;
static packet_queue *tail = NULL;

static int packet_count = 0;
static int queue_size = 0;

static void packet_handler(u_char *user, const struct pcap_pkthdr *header, const u_char *data) {
    packet_info *packet = malloc(sizeof(packet_info));
    packet->header = *header;
    packet->data = malloc(header->len);
    memcpy(packet->data, data, header->len);

    packet_queue *new_packet = malloc(sizeof(packet_queue));
    new_packet->packet = packet;
    new_packet->next = NULL;

    if (head == NULL) {
        head = tail = new_packet;
    } else {
        tail->next = new_packet;
        tail = new_packet;
    }

    packet_count++;
    queue_size++;
}

static void print_packet(packet_info *packet) {
    printf("Packet length: %d\n", packet->header.len);
    printf("Packet data: ");
    for (int i = 0; i < packet->header.len; i++) {
        printf("%02x ", packet->data[i]);
    }
    printf("\n\n");
}

static void print_packets() {
    packet_queue *current_packet = head;

    while (current_packet != NULL) {
        print_packet(current_packet->packet);
        current_packet = current_packet->next;
    }
}

static void free_packets() {
    packet_queue *current_packet = head;

    while (current_packet != NULL) {
        packet_queue *next = current_packet->next;
        free(current_packet->packet->data);
        free(current_packet->packet);
        free(current_packet);
        current_packet = next;
    }

    head = tail = NULL;
    packet_count = 0;
    queue_size = 0;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *device = argv[1];
    char errbuf[PCAP_ERRBUF_SIZE];

    pcap_t *handle = pcap_open_live(device, MAX_PACKET_SIZE, 0, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "pcap_open_live(): %s\n", errbuf);
        return EXIT_FAILURE;
    }

    if (pcap_loop(handle, -1, packet_handler, NULL) < 0) {
        fprintf(stderr, "pcap_loop(): %s\n", pcap_geterr(handle));
        pcap_close(handle);
        return EXIT_FAILURE;
    }

    pcap_close(handle);

    print_packets();
    free_packets();

    return EXIT_SUCCESS;
}