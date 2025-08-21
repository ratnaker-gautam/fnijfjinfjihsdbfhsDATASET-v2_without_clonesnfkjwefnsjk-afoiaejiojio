//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#define MAX_SAMPLES 100
#define SAMPLE_INTERVAL_MS 1000 // 1 second

typedef struct {
    time_t timestamp;
    size_t ram_usage_bytes;
} RamUsageSample;

size_t get_ram_usage_bytes(void) {
    FILE *fp = fopen("/proc/self/statm", "r");
    if (fp == NULL) {
        return 0;
    }

    unsigned long vsize;
    if (fscanf(fp, "%*d %*s %*s %*s %*s %*s %lu", &vsize)!= 1) {
        fclose(fp);
        return 0;
    }

    fclose(fp);
    return vsize * 1024; // Convert to bytes
}

int main(void) {
    RamUsageSample samples[MAX_SAMPLES];
    size_t num_samples = 0;

    while (true) {
        time_t now = time(NULL);

        if (num_samples >= MAX_SAMPLES) {
            for (int i = 0; i < MAX_SAMPLES - 1; i++) {
                samples[i] = samples[i + 1];
            }
            num_samples--;
        }

        RamUsageSample sample = {
           .timestamp = now,
           .ram_usage_bytes = get_ram_usage_bytes()
        };
        samples[num_samples++] = sample;

        sleep(SAMPLE_INTERVAL_MS);
    }

    return 0;
}