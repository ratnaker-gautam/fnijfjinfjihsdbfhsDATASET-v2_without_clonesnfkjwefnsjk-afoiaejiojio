//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SAMPLES 100

typedef struct {
    size_t timestamp;
    size_t usage;
} Sample;

static Sample samples[MAX_SAMPLES] = {{0}};
static int sample_count = 0;

void add_sample(size_t timestamp, size_t usage) {
    if (sample_count >= MAX_SAMPLES) {
        fprintf(stderr, "Error: Sample buffer is full!\n");
        return;
    }
    samples[sample_count++] = (Sample){.timestamp = timestamp,.usage = usage};
}

void print_samples() {
    if (sample_count == 0) {
        printf("No samples collected yet.\n");
        return;
    }
    printf("Timestamp\t\tRAM Usage (bytes)\n");
    for (int i = 0; i < sample_count; i++) {
        printf("%lu\t\t%lu\n", samples[i].timestamp, samples[i].usage);
    }
}

int main() {
    size_t total_usage = 0;
    size_t prev_usage = 0;
    bool first_sample = true;

    while (true) {
        size_t current_usage = malloc_usable_size(NULL);
        if (first_sample) {
            first_sample = false;
            prev_usage = current_usage;
        } else {
            size_t delta = current_usage - prev_usage;
            total_usage += delta;
            add_sample(time(NULL), total_usage);
            prev_usage = current_usage;
        }
        usleep(100000); // Sleep for 100ms
    }

    return 0;
}