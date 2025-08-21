//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/time.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <sys/resource.h>

#define NUM_SAMPLES 10
#define SAMPLE_INTERVAL 1 // Seconds

typedef struct {
    float usage;
    time_t timestamp;
} Sample;

void get_cpu_usage(Sample* sample) {
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    sample->usage = ((float)usage.ru_utime.tv_sec + (float)usage.ru_stime.tv_sec +
                     (float)usage.ru_utime.tv_usec + (float)usage.ru_stime.tv_usec) / 1000000;
}

int main() {
    FILE* fp = fopen("cpu_usage.log", "w");
    if (fp == NULL) {
        printf("Error: Unable to create log file.\n");
        return 1;
    }

    Sample samples[NUM_SAMPLES];
    int i = 0;

    while (1) {
        get_cpu_usage(&samples[i]);
        fprintf(fp, "%f\n", samples[i].usage);

        if (++i >= NUM_SAMPLES) {
            i = 0;
        }

        sleep(SAMPLE_INTERVAL);
    }

    fclose(fp);
    return 0;
}