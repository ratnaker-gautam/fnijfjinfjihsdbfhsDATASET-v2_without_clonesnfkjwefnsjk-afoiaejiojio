//LLAMA2-13B DATASET v1.0 Category: CPU usage monitor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <time.h>

#define CPU_FREQ 24000000 // CPU frequency in Hz
#define SAMPLING_RATE 1000 // Sampling rate in Hz

// Structure to store CPU usage data
typedef struct {
    unsigned int idle_time; // Time spent in IDLE state
    unsigned int user_time; // Time spent in USER state
    unsigned int nice_time; // Time spent in NICE state
    unsigned int system_time; // Time spent in SYSTEM state
    unsigned int idle_count; // Number of IDLE state transitions
    unsigned int user_count; // Number of USER state transitions
    unsigned int nice_count; // Number of NICE state transitions
    unsigned int system_count; // Number of SYSTEM state transitions
} cpu_usage_t;

// Function to get CPU usage data
void get_cpu_usage(cpu_usage_t *usage) {
    // Get current CPU frequency
    unsigned int freq = syscall(SYS_getcpu) / CPU_FREQ;

    // Calculate time spent in each state
    usage->idle_time = freq * SAMPLING_RATE * usage->idle_count;
    usage->user_time = freq * SAMPLING_RATE * usage->user_count;
    usage->nice_time = freq * SAMPLING_RATE * usage->nice_count;
    usage->system_time = freq * SAMPLING_RATE * usage->system_count;

    // Increment counter for each state
    usage->idle_count++;
    usage->user_count++;
    usage->nice_count++;
    usage->system_count++;
}

// Function to print CPU usage data
void print_cpu_usage(cpu_usage_t *usage) {
    printf("CPU Usage:\n");
    printf("  IDLE: %3.2f %% (%u seconds)\n",
           (usage->idle_time * 100) / SAMPLING_RATE,
           usage->idle_time);
    printf("  USER: %3.2f %% (%u seconds)\n",
           (usage->user_time * 100) / SAMPLING_RATE,
           usage->user_time);
    printf("  NICE: %3.2f %% (%u seconds)\n",
           (usage->nice_time * 100) / SAMPLING_RATE,
           usage->nice_time);
    printf("  SYSTEM: %3.2f %% (%u seconds)\n",
           (usage->system_time * 100) / SAMPLING_RATE,
           usage->system_time);
}

int main() {
    // Initialize CPU usage data
    cpu_usage_t usage;
    usage.idle_time = 0;
    usage.user_time = 0;
    usage.nice_time = 0;
    usage.system_time = 0;
    usage.idle_count = 0;
    usage.user_count = 0;
    usage.nice_count = 0;
    usage.system_count = 0;

    // Loop forever
    while (1) {
        // Get CPU usage data
        get_cpu_usage(&usage);

        // Print CPU usage data
        print_cpu_usage(&usage);

        // Sleep for 1 second
        usleep(1000000);
    }

    return 0;
}