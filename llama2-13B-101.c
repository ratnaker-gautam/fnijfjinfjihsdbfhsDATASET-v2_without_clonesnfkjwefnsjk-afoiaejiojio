//LLAMA2-13B DATASET v1.0 Category: CPU usage monitor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>
#include <sys/syscall.h>
#include <sys/time.h>

#define MAX_CPU_USAGE 100
#define SAMPLING_RATE 1000

struct cpu_usage {
    unsigned long long int prev_usage;
    unsigned long long int curr_usage;
    unsigned long long int max_usage;
};

static inline unsigned long long int get_cpu_usage(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (unsigned long long int)ts.tv_sec * 1000000000 + ts.tv_nsec;
}

static inline void update_cpu_usage(struct cpu_usage *cpu) {
    unsigned long long int usage = get_cpu_usage();
    if (usage > cpu->max_usage) {
        cpu->max_usage = usage;
    }
    cpu->curr_usage = usage;
    cpu->prev_usage = cpu->curr_usage;
}

int main(void) {
    struct cpu_usage cpu;
    cpu.prev_usage = 0;
    cpu.curr_usage = 0;
    cpu.max_usage = 0;

    while (1) {
        update_cpu_usage(&cpu);
        if (cpu.curr_usage > cpu.prev_usage) {
            printf("CPU usage: %llu%% (%.3f%% increase)\n",
                   (unsigned long long int)cpu.curr_usage * 100 / SAMPLING_RATE,
                   (double)cpu.curr_usage - (double)cpu.prev_usage * 100 / SAMPLING_RATE);
            if (cpu.curr_usage > MAX_CPU_USAGE) {
                printf("CPU usage exceeded %llu%% threshold\n",
                       (unsigned long long int)MAX_CPU_USAGE * 100 / SAMPLING_RATE);
            }
        }
        sleep(1);
    }
    return 0;
}