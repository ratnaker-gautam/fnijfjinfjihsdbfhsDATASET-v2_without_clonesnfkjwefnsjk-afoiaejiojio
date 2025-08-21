//LLAMA2-13B DATASET v1.0 Category: CPU usage monitor ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/resource.h>
#include <unistd.h>

#define MAX_CPU_USAGE 100
#define SAMPLING_RATE 1000

struct cpu_usage {
    unsigned long long total_time;
    unsigned long long idle_time;
    unsigned long long busy_time;
};

static void init_cpu_usage(struct cpu_usage *cpu) {
    cpu->total_time = 0;
    cpu->idle_time = 0;
    cpu->busy_time = 0;
}

static void update_cpu_usage(struct cpu_usage *cpu) {
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    cpu->total_time += usage.ru_utime.tv_sec;
    cpu->idle_time += usage.ru_stime.tv_sec;
    cpu->busy_time += usage.ru_utime.tv_sec;
}

static void print_cpu_usage(struct cpu_usage *cpu) {
    printf("CPU Usage: \n");
    printf("  Total Time: %llu sec\n", cpu->total_time);
    printf("  Idle Time: %llu sec\n", cpu->idle_time);
    printf("  Busy Time: %llu sec\n", cpu->busy_time);
}

int main() {
    struct cpu_usage cpu;
    init_cpu_usage(&cpu);

    while (1) {
        update_cpu_usage(&cpu);
        print_cpu_usage(&cpu);

        // Do some busy work here to consume CPU resources
        for (int i = 0; i < 1000; i++) {
            int x = 5 + i;
            int y = 10 - i;
            printf("%d + %d = %d\n", x, y, x + y);
        }

        // Sleep for a bit to allow the CPU to idle
        sleep(1);
    }

    return 0;
}