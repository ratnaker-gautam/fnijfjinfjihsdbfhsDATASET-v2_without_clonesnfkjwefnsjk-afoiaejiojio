//LLAMA2-13B DATASET v1.0 Category: CPU usage monitor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/syscall.h>
#include <unistd.h>

#define CPU_THRESHOLD 80
#define CPU_SAMPLING_RATE 1000
#define CPU_HISTORY_SIZE 10

struct cpu_history {
    int count;
    double total_time;
    double max_time;
};

static struct cpu_history cpu_history[CPU_HISTORY_SIZE];
static int history_index = 0;

void cpu_sample(void) {
    double current_time = syscall(SYS_gettimeofday);
    double elapsed_time = current_time - cpu_history[history_index].total_time;
    cpu_history[history_index].count++;
    cpu_history[history_index].total_time += elapsed_time;
    if (elapsed_time > cpu_history[history_index].max_time) {
        cpu_history[history_index].max_time = elapsed_time;
    }
    history_index = (history_index + 1) % CPU_HISTORY_SIZE;
}

void print_cpu_usage(void) {
    double avg_cpu_usage = 0;
    for (int i = 0; i < CPU_HISTORY_SIZE; i++) {
        avg_cpu_usage += cpu_history[i].count * (cpu_history[i].total_time / CPU_SAMPLING_RATE);
    }
    avg_cpu_usage /= CPU_HISTORY_SIZE;
    printf("CPU Usage: %f%%\n", avg_cpu_usage * 100);
}

int main(void) {
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stdout, NULL, _IONBF, 0);

    for (int i = 0; i < CPU_HISTORY_SIZE; i++) {
        cpu_history[i].count = 0;
        cpu_history[i].total_time = 0;
        cpu_history[i].max_time = 0;
    }

    while (1) {
        cpu_sample();
        print_cpu_usage();
        usleep(100000);
    }

    return 0;
}