//Code Llama-13B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PACKET_SIZE 1024
#define BUFFER_SIZE 1024
#define NUM_PACKETS 1000

struct packet {
    int id;
    double arrival_time;
    double processing_time;
    double delay;
};

void calculate_qos(struct packet packets[], int num_packets, double qos) {
    int i;
    double sum_delay = 0.0;
    double min_delay = 1000.0;
    double max_delay = 0.0;
    double avg_delay = 0.0;

    for (i = 0; i < num_packets; i++) {
        sum_delay += packets[i].delay;
        min_delay = (packets[i].delay < min_delay) ? packets[i].delay : min_delay;
        max_delay = (packets[i].delay > max_delay) ? packets[i].delay : max_delay;
    }

    avg_delay = sum_delay / num_packets;

    printf("QoS: %.2f\n", qos);
    printf("Min delay: %.2f ms\n", min_delay * 1000);
    printf("Max delay: %.2f ms\n", max_delay * 1000);
    printf("Avg delay: %.2f ms\n", avg_delay * 1000);
}

int main() {
    int i;
    double qos;
    struct packet packets[NUM_PACKETS];

    for (i = 0; i < NUM_PACKETS; i++) {
        packets[i].id = i + 1;
        packets[i].arrival_time = (double)rand() / RAND_MAX;
        packets[i].processing_time = (double)rand() / RAND_MAX;
        packets[i].delay = packets[i].arrival_time + packets[i].processing_time;
    }

    qos = (double)rand() / RAND_MAX;

    calculate_qos(packets, NUM_PACKETS, qos);

    return 0;
}