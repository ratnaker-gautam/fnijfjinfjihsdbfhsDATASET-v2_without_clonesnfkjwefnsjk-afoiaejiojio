//LLAMA2-13B DATASET v1.0 Category: CPU usage monitor ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>

#define MAX_CPU_USAGE 100
#define CPU_SAMPLING_RATE 1000

struct cpu_usage {
    unsigned int prev_usage;
    unsigned int curr_usage;
    unsigned int delta;
};

static inline void init_cpu_usage(struct cpu_usage *usage) {
    usage->prev_usage = 0;
    usage->curr_usage = 0;
    usage->delta = 0;
}

static inline void update_cpu_usage(struct cpu_usage *usage) {
    unsigned int curr_usage = syscall(SYS_getcpu);
    usage->curr_usage = curr_usage;
    usage->delta = curr_usage - usage->prev_usage;
    usage->prev_usage = curr_usage;
}

static inline void print_cpu_usage(struct cpu_usage *usage) {
    printf("CPU Usage: %3.2f %%\n", (double)usage->delta / CPU_SAMPLING_RATE * 100);
}

int main(void) {
    struct cpu_usage usage;
    init_cpu_usage(&usage);

    while (1) {
        update_cpu_usage(&usage);
        print_cpu_usage(&usage);

        // Do some magic here! 🎩
        if (usage.delta > MAX_CPU_USAGE) {
            printf("CPU usage exceeded %d %%! 😱\n", MAX_CPU_USAGE);
        }

        // Take a nap! 😴
        sleep(1);
    }

    return 0;
}