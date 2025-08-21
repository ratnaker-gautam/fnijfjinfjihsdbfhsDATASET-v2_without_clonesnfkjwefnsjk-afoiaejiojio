//LLAMA2-13B DATASET v1.0 Category: CPU usage monitor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <time.h>

#define CPU_FREQ 24000000

struct cpu_usage {
    unsigned long long prev_usage;
    unsigned long long curr_usage;
    unsigned long long delta_usage;
};

static struct cpu_usage usage;

void init_usage() {
    usage.prev_usage = 0;
    usage.curr_usage = 0;
    usage.delta_usage = 0;
}

void monitor_cpu() {
    unsigned long long curr_usage;
    unsigned long long prev_usage;

    // Get current CPU usage
    curr_usage = syscall(SYS_getcpu, 0);

    // Calculate delta CPU usage
    prev_usage = usage.prev_usage;
    usage.delta_usage = curr_usage - prev_usage;

    // Update previous CPU usage
    usage.prev_usage = curr_usage;

    // Print CPU usage
    printf("CPU Usage: %llu%%\n", (usage.delta_usage * 100) / CPU_FREQ);
}

int main() {
    init_usage();

    while (1) {
        monitor_cpu();
        sleep(1);
    }

    return 0;
}