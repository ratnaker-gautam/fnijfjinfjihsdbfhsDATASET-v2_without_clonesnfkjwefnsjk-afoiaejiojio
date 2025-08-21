//LLAMA2-13B DATASET v1.0 Category: CPU usage monitor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/syscall.h>
#include <unistd.h>

#define CPU_THRESHOLD 75
#define CPU_SAMPLING_RATE 1000
#define CPU_BUFFER_SIZE 1024

struct cpu_usage {
    unsigned long long prev_usage;
    unsigned long long curr_usage;
    unsigned long long delta_usage;
};

static inline void update_cpu_usage(struct cpu_usage *usage) {
    unsigned long long curr_usage = syscall(SYS_getcpu, 0);
    usage->curr_usage = curr_usage;
    usage->delta_usage = curr_usage - usage->prev_usage;
    usage->prev_usage = curr_usage;
}

static inline void print_cpu_usage(struct cpu_usage *usage) {
    printf("CPU Usage: %llu%% (%llu/%llu)\n",
           (usage->curr_usage * 100) / CPU_SAMPLING_RATE,
           usage->delta_usage,
           CPU_BUFFER_SIZE);
}

int main() {
    struct cpu_usage usage;
    usage.prev_usage = 0;
    usage.curr_usage = 0;
    usage.delta_usage = 0;

    while (1) {
        update_cpu_usage(&usage);
        print_cpu_usage(&usage);

        if (usage.delta_usage > CPU_THRESHOLD) {
            printf("CPU usage exceeded threshold! (%llu/%llu)\n",
                   usage.delta_usage, CPU_THRESHOLD);
        }

        usleep(CPU_SAMPLING_RATE);
    }

    return 0;
}