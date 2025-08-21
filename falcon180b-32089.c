//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <unistd.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define SAMPLE_INTERVAL 1
#define MAX_SAMPLES 100

struct sample {
    time_t timestamp;
    float cpu_usage;
};

int main() {
    int i, num_samples = 0;
    struct rusage usage;
    struct sample samples[MAX_SAMPLES];
    FILE *output_file;

    output_file = fopen("cpu_usage.csv", "w");

    if (output_file == NULL) {
        fprintf(stderr, "Error: Could not open output file.\n");
        exit(1);
    }

    fprintf(output_file, "Timestamp,CPU Usage (%)\n");

    while (num_samples < MAX_SAMPLES) {
        getrusage(RUSAGE_SELF, &usage);
        samples[num_samples].timestamp = time(NULL);
        samples[num_samples].cpu_usage = (float)usage.ru_utime.tv_sec +
                                         (float)usage.ru_utime.tv_usec / 1000000;
        num_samples++;

        if (num_samples == MAX_SAMPLES) {
            break;
        }

        usleep(SAMPLE_INTERVAL * 1000000);
    }

    for (i = 0; i < num_samples; i++) {
        fprintf(output_file, "%ld,%.2f\n", samples[i].timestamp, samples[i].cpu_usage);
    }

    fclose(output_file);

    return 0;
}