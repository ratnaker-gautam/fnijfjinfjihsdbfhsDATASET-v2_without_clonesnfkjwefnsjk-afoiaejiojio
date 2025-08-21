//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LOG_LEN 1024
#define MIN_LOG_LEN 10
#define N_SAMPLES 1000

typedef struct {
    int timestamp;
    double value;
} log_entry_t;

static void process_log(log_entry_t *log, int n_log) {
    double mean = 0;
    double stddev = 0;
    double min_val = INFINITY;
    double max_val = -INFINITY;
    int i;

    for (i = 0; i < n_log; i++) {
        if (log[i].value < min_val) {
            min_val = log[i].value;
        }
        if (log[i].value > max_val) {
            max_val = log[i].value;
        }
        mean += log[i].value;
    }
    mean /= n_log;
    stddev = sqrt(mean * (1 - mean / n_log));

    printf("Log Analysis Report\n");
    printf("------------------------\n");
    printf("Minimum Value: %f\n", min_val);
    printf("Maximum Value: %f\n", max_val);
    printf("Mean Value: %f\n", mean);
    printf("Standard Deviation: %f\n", stddev);
}

int main(void) {
    log_entry_t log[N_SAMPLES];
    int i;

    // Generate sample log data
    for (i = 0; i < N_SAMPLES; i++) {
        log[i].timestamp = i * 1000;
        log[i].value = (double)i / 10.0;
    }

    process_log(log, N_SAMPLES);

    return 0;
}