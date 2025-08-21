//LLAMA2-13B DATASET v1.0 Category: CPU usage monitor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>

#define CPU_THRESHOLD 80
#define SAMPLE_RATE 1000

struct cpu_usage {
    unsigned long prev_usage;
    unsigned long curr_usage;
    unsigned long delta;
};

static struct cpu_usage cpu_usage;

void init_cpu_usage() {
    cpu_usage.prev_usage = syscall(SYS_getcpu, 0);
    cpu_usage.curr_usage = 0;
    cpu_usage.delta = 0;
}

void update_cpu_usage() {
    cpu_usage.curr_usage = syscall(SYS_getcpu, 0);
    cpu_usage.delta = cpu_usage.curr_usage - cpu_usage.prev_usage;
    cpu_usage.prev_usage = cpu_usage.curr_usage;
}

void print_cpu_usage() {
    printf("CPU Usage: %lu%%\n", (cpu_usage.delta * 100) / SAMPLE_RATE);
}

int main() {
    init_cpu_usage();

    while (1) {
        update_cpu_usage();
        print_cpu_usage();

        // simulate some random workload
        for (int i = 0; i < 100; i++) {
            if (rand() % 2) {
                // do some CPU-intensive task
                for (int j = 0; j < 1000; j++) {
                    // do nothing
                }
            } else {
                // do some I/O-intensive task
                for (int j = 0; j < 1000; j++) {
                    read(0, NULL, 0);
                }
            }
        }

        // sleep for a bit
        usleep(100000);
    }

    return 0;
}