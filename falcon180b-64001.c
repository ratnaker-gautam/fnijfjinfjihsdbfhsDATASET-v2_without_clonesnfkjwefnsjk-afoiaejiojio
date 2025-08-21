//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <sys/resource.h>

#define MAX_SAMPLES 100

struct sample {
    time_t timestamp;
    size_t rss;
};

bool init_rlimit(void) {
    struct rlimit rlim;
    if (getrlimit(RLIMIT_DATA, &rlim) == -1) {
        perror("getrlimit");
        return false;
    }
    return true;
}

size_t get_rss(void) {
    struct rusage usage;
    if (getrusage(RUSAGE_SELF, &usage) == -1) {
        perror("getrusage");
        return 0;
    }
    return usage.ru_maxrss;
}

void add_sample(struct sample *samples, size_t index, time_t timestamp, size_t rss) {
    if (index >= MAX_SAMPLES) {
        index = 0;
    }
    samples[index].timestamp = timestamp;
    samples[index].rss = rss;
}

void print_samples(const struct sample *samples, size_t count) {
    time_t prev_timestamp = 0;
    size_t prev_rss = 0;

    for (size_t i = 0; i < count; ++i) {
        const struct sample *sample = &samples[i];
        time_t timestamp_diff = sample->timestamp - prev_timestamp;
        size_t rss_diff = sample->rss - prev_rss;
        double rss_mb = (double)rss_diff / (1024 * 1024);

        printf("%.2f MB @ %ld seconds\n", rss_mb, timestamp_diff);

        prev_timestamp = sample->timestamp;
        prev_rss = sample->rss;
    }
}

int main(void) {
    struct sample samples[MAX_SAMPLES];
    size_t sample_count = 0;

    if (!init_rlimit()) {
        return 1;
    }

    while (true) {
        time_t timestamp = time(NULL);
        size_t rss = get_rss();

        add_sample(samples, sample_count % MAX_SAMPLES, timestamp, rss);
        ++sample_count;

        if (sample_count >= MAX_SAMPLES) {
            print_samples(samples, MAX_SAMPLES);
            sample_count = 0;
        }

        sleep(1);
    }

    return 0;
}