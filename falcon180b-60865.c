//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>

#define MAX_CPU_USAGE 100
#define NUM_SAMPLES 10

static double cpu_usage[MAX_CPU_USAGE];
static int num_samples = 0;

void read_cpu_usage() {
    FILE *fp;
    char line[1024];

    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        printf("Error: Cannot open /proc/stat\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strstr(line, "cpu")!= NULL) {
            sscanf(line, "cpu %*d %*d %*d %*d %*d %d", &cpu_usage[num_samples]);
            num_samples++;
            if (num_samples >= MAX_CPU_USAGE) {
                num_samples = MAX_CPU_USAGE;
            }
        }
    }

    fclose(fp);
}

void print_cpu_usage() {
    int i, j;
    double total_cpu_usage = 0;

    printf("CPU Usage (last %d samples):\n", num_samples);
    for (i = 0; i < num_samples; i++) {
        printf("%d.%d%% ", (int)cpu_usage[i], (int)((cpu_usage[i] - (int)cpu_usage[i]) * 100));
        total_cpu_usage += cpu_usage[i];
    }
    printf("\nAverage CPU usage: %.2f%%\n", total_cpu_usage / num_samples);
}

int main() {
    int i;

    for (i = 0; i < NUM_SAMPLES; i++) {
        read_cpu_usage();
        sleep(1);
    }

    print_cpu_usage();

    return 0;
}