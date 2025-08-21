//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SAMPLES 1000
#define SAMPLE_INTERVAL_SECONDS 1

typedef struct {
    time_t timestamp;
    size_t ram_usage;
} RamUsageSample;

void record_ram_usage_sample() {
    RamUsageSample sample;
    time(&sample.timestamp);
    sample.ram_usage = malloc_usable_size(NULL);
    add_ram_usage_sample(&sample);
}

void add_ram_usage_sample(RamUsageSample* sample) {
    static RamUsageSample samples[MAX_SAMPLES];
    static int sample_count = 0;

    if (sample_count >= MAX_SAMPLES) {
        printf("Maximum number of samples reached. Stopping.\n");
        exit(1);
    }

    samples[sample_count++] = *sample;
}

void print_ram_usage_samples() {
    static RamUsageSample samples[MAX_SAMPLES];
    static int sample_count = 0;

    if (sample_count == 0) {
        printf("No samples recorded yet.\n");
        return;
    }

    printf("RAM usage samples:\n");
    for (int i = 0; i < sample_count; i++) {
        RamUsageSample sample = samples[i];
        time_t now = time(NULL);
        int seconds_since_sample = difftime(now, sample.timestamp);

        printf("%lu seconds since sample: %lu\n", seconds_since_sample, sample.ram_usage);
    }
}

int main() {
    setbuf(stdout, NULL);

    while (1) {
        record_ram_usage_sample();
        sleep(SAMPLE_INTERVAL_SECONDS);
    }

    return 0;
}