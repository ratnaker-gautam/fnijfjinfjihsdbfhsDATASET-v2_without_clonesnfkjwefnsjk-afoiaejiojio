//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_MEMORY 1000000 // 1 MB
#define MAX_SAMPLES 1000 // maximum number of samples to store

typedef struct {
    size_t memory;
    time_t timestamp;
} Sample;

Sample samples[MAX_SAMPLES];
size_t current_memory;

void init() {
    current_memory = 0;
    for (int i = 0; i < MAX_SAMPLES; i++) {
        samples[i].memory = 0;
        samples[i].timestamp = 0;
    }
}

void update_memory() {
    current_memory = 0;
    for (int i = 0; i < MAX_SAMPLES; i++) {
        current_memory += samples[i].memory;
    }
}

void add_sample() {
    if (current_memory >= MAX_MEMORY) {
        printf("ERROR: Memory limit reached!\n");
        exit(1);
    }

    Sample sample;
    sample.memory = current_memory;
    sample.timestamp = time(NULL);

    for (int i = 0; i < MAX_SAMPLES - 1; i++) {
        samples[i] = samples[i + 1];
    }

    samples[MAX_SAMPLES - 1] = sample;
}

void print_samples() {
    printf("Samples:\n");
    for (int i = 0; i < MAX_SAMPLES; i++) {
        printf("%zu bytes at %s\n", samples[i].memory, ctime(&samples[i].timestamp));
    }
}

int main() {
    init();

    while (true) {
        update_memory();
        add_sample();

        if (current_memory >= MAX_MEMORY) {
            print_samples();
            break;
        }

        sleep(1);
    }

    return 0;
}