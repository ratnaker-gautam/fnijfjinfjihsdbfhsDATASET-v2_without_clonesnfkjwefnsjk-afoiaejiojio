//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_SAMPLES 100
#define INTERVAL 1000 // in milliseconds

typedef struct {
    time_t timestamp;
    int packet_size;
} Sample;

Sample samples[MAX_SAMPLES];
int sample_count = 0;

void add_sample(int packet_size) {
    Sample new_sample;
    new_sample.timestamp = time(NULL);
    new_sample.packet_size = packet_size;
    samples[sample_count++] = new_sample;
    if (sample_count >= MAX_SAMPLES) {
        sample_count = 0;
    }
}

double get_average_packet_size() {
    double sum = 0;
    int count = 0;
    for (int i = 0; i < sample_count; i++) {
        sum += samples[i].packet_size;
        count++;
    }
    return sum / count;
}

int main() {
    srand(time(NULL));

    int packet_sizes[] = {50, 100, 150, 200, 250};
    int num_packet_sizes = sizeof(packet_sizes) / sizeof(packet_sizes[0]);

    for (int i = 0; i < num_packet_sizes; i++) {
        for (int j = 0; j < 10; j++) {
            add_sample(packet_sizes[i]);
            sleep(INTERVAL / 1000);
        }
    }

    double average_packet_size = get_average_packet_size();
    printf("Average packet size: %.2f bytes\n", average_packet_size);

    return 0;
}