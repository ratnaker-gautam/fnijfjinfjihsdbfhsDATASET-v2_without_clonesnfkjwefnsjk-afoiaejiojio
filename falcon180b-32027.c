//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SAMPLES 100
#define SAMPLE_INTERVAL_MS 1000

struct sample {
    time_t timestamp;
    int packet_loss;
    int jitter;
    int latency;
};

void print_sample(struct sample *sample) {
    char timestamp_str[20];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", localtime(&sample->timestamp));
    printf("Timestamp: %s\n", timestamp_str);
    printf("Packet Loss: %d%%\n", sample->packet_loss);
    printf("Jitter: %d ms\n", sample->jitter);
    printf("Latency: %d ms\n\n", sample->latency);
}

void add_sample(struct sample *samples, int index, int packet_loss, int jitter, int latency) {
    if (index >= 0 && index < MAX_SAMPLES) {
        samples[index].timestamp = time(NULL);
        samples[index].packet_loss = packet_loss;
        samples[index].jitter = jitter;
        samples[index].latency = latency;
    }
}

int main() {
    struct sample samples[MAX_SAMPLES];
    int num_samples = 0;

    srand(time(NULL));

    while (1) {
        int packet_loss = rand() % 101;
        int jitter = rand() % 51;
        int latency = rand() % 101;

        add_sample(samples, num_samples % MAX_SAMPLES, packet_loss, jitter, latency);
        num_samples++;

        sleep(SAMPLE_INTERVAL_MS);
    }

    return 0;
}