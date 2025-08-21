//LLAMA2-13B DATASET v1.0 Category: CPU usage monitor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <sys/syscall.h>

#define CPU_THRESHOLD 75
#define CPU_COLOR_GREEN 32
#define CPU_COLOR_YELLOW 48
#define CPU_COLOR_RED 64

struct cpu_usage {
    int prev_usage;
    int curr_usage;
};

static struct cpu_usage cpu_usage;

void init_cpu_usage() {
    cpu_usage.prev_usage = 0;
    cpu_usage.curr_usage = 0;
}

void update_cpu_usage() {
    cpu_usage.curr_usage = syscall(SYS_getcpu) % 100;
    if (cpu_usage.curr_usage > CPU_THRESHOLD) {
        if (cpu_usage.prev_usage <= CPU_THRESHOLD) {
            printf("CPU usage has exceeded %d%%, time to party!%s", CPU_THRESHOLD,
                   (cpu_usage.prev_usage == 0) ? " 🎉" : " 😱");
            if (cpu_usage.curr_usage > CPU_THRESHOLD) {
                printf(" 🔥 CPU is on 🔥%s\n", (cpu_usage.prev_usage == 0) ? " 😵" : " 😈");
            }
        }
        cpu_usage.prev_usage = cpu_usage.curr_usage;
    }
}

void print_cpu_usage() {
    if (cpu_usage.prev_usage == 0) {
        printf("CPU usage: %d%%%s\n", cpu_usage.curr_usage,
               (cpu_usage.curr_usage > CPU_THRESHOLD) ? " 🔥" : " 😐");
    }
}

int main() {
    init_cpu_usage();

    while (1) {
        update_cpu_usage();
        print_cpu_usage();
        usleep(100000);
    }

    return 0;
}