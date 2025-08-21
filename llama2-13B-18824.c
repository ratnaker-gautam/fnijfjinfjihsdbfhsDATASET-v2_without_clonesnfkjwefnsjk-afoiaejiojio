//LLAMA2-13B DATASET v1.0 Category: CPU usage monitor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 1024

struct perf_data {
    double usage;
    double max_usage;
};

void init_perf_data(struct perf_data *data) {
    data->usage = 0;
    data->max_usage = 0;
}

void update_perf_data(struct perf_data *data, double usage) {
    data->usage = usage;
    if (usage > data->max_usage) {
        data->max_usage = usage;
    }
}

void print_perf_data(struct perf_data *data) {
    printf("CPU Usage: %f%% (max: %f%%)\n", data->usage * 100, data->max_usage * 100);
}

int main(void) {
    struct perf_data data;
    init_perf_data(&data);

    double prev_time = -1;
    double curr_time;
    double elapsed_time;

    while (1) {
        curr_time = gettimeofday() / 1000;
        elapsed_time = curr_time - prev_time;

        prev_time = curr_time;

        update_perf_data(&data, (elapsed_time / N) * 100);

        print_perf_data(&data);

        if (data.usage > 95) {
            printf("CPU usage exceeds 95%! Consider reducing the load or upgrading your hardware.\n");
        }
    }

    return 0;
}