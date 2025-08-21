//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PACKETS 100

typedef struct {
    int id;
    int size;
    int priority;
} Packet;

void init_packets(Packet packets[]) {
    for (int i = 0; i < MAX_PACKETS; i++) {
        packets[i].id = i;
        packets[i].size = rand() % 100;
        packets[i].priority = rand() % 10;
    }
}

void print_packet(Packet packet) {
    printf("Packet %d has size %d and priority %d\n", packet.id, packet.size, packet.priority);
}

void sort_packets(Packet packets[]) {
    for (int i = 0; i < MAX_PACKETS - 1; i++) {
        for (int j = 0; j < MAX_PACKETS - i - 1; j++) {
            if (packets[j].priority > packets[j + 1].priority) {
                Packet temp = packets[j];
                packets[j] = packets[j + 1];
                packets[j + 1] = temp;
            }
        }
    }
}

int main() {
    Packet packets[MAX_PACKETS];
    init_packets(packets);
    printf("Unsorted packets:\n");
    for (int i = 0; i < MAX_PACKETS; i++) {
        print_packet(packets[i]);
    }
    sort_packets(packets);
    printf("\nSorted packets by priority:\n");
    for (int i = 0; i < MAX_PACKETS; i++) {
        print_packet(packets[i]);
    }
    return 0;
}