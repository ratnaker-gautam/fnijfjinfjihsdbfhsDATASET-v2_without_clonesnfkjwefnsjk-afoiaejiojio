//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PACKETS 100
#define PACKET_SIZE 100

struct packet {
    int id;
    int size;
    int priority;
    int delay;
};

int main() {
    struct packet packets[MAX_PACKETS];
    int num_packets = 0;
    int total_size = 0;
    int total_delay = 0;

    // Initialize packets
    packets[num_packets].id = 1;
    packets[num_packets].size = 50;
    packets[num_packets].priority = 1;
    packets[num_packets].delay = 10;
    num_packets++;

    packets[num_packets].id = 2;
    packets[num_packets].size = 100;
    packets[num_packets].priority = 2;
    packets[num_packets].delay = 20;
    num_packets++;

    packets[num_packets].id = 3;
    packets[num_packets].size = 150;
    packets[num_packets].priority = 3;
    packets[num_packets].delay = 30;
    num_packets++;

    // Calculate total size and delay
    for (int i = 0; i < num_packets; i++) {
        total_size += packets[i].size;
        total_delay += packets[i].delay;
    }

    // Print results
    printf("Total size: %d bytes\n", total_size);
    printf("Total delay: %d ms\n", total_delay);

    return 0;
}