//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PACKET_SIZE 1024
#define MAX_PACKET_NUM 100

typedef struct {
    int src_ip;
    int dest_ip;
    int src_port;
    int dest_port;
    int size;
    int delay;
    int loss;
    int jitter;
} packet_t;

void init_packet(packet_t* pkt) {
    pkt->src_ip = rand() % 256;
    pkt->dest_ip = rand() % 256;
    pkt->src_port = rand() % 65535;
    pkt->dest_port = rand() % 65535;
    pkt->size = rand() % MAX_PACKET_SIZE + 1;
    pkt->delay = rand() % 50;
    pkt->loss = rand() % 10;
    pkt->jitter = rand() % 10;
}

void print_packet(packet_t* pkt) {
    printf("Src IP: %d\n", pkt->src_ip);
    printf("Dest IP: %d\n", pkt->dest_ip);
    printf("Src Port: %d\n", pkt->src_port);
    printf("Dest Port: %d\n", pkt->dest_port);
    printf("Size: %d\n", pkt->size);
    printf("Delay: %d\n", pkt->delay);
    printf("Loss: %d\n", pkt->loss);
    printf("Jitter: %d\n", pkt->jitter);
}

int main() {
    packet_t packet_array[MAX_PACKET_NUM];
    int packet_count = 0;

    srand(time(NULL));

    while (packet_count < MAX_PACKET_NUM) {
        packet_t* pkt = &packet_array[packet_count];
        init_packet(pkt);
        packet_count++;
    }

    printf("Packet Array:\n");
    for (int i = 0; i < MAX_PACKET_NUM; i++) {
        print_packet(&packet_array[i]);
    }

    return 0;
}