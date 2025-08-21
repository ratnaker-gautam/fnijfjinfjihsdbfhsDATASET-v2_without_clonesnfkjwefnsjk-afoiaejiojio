//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>

#define KB 1024
#define MB (KB * KB)
#define GB (MB * KB)
#define TB (GB * KB)
#define DISPLAY_REFRESH_RATE_MS 1000
#define NUM_MEASUREMENTS 10

typedef struct {
    double user_time;
    double system_time;
    double total_time;
} cpu_usage_t;

cpu_usage_t get_cpu_usage() {
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    cpu_usage_t cpu_usage;
    cpu_usage.user_time = usage.ru_utime.tv_sec + usage.ru_utime.tv_usec / 1000000.0;
    cpu_usage.system_time = usage.ru_stime.tv_sec + usage.ru_stime.tv_usec / 1000000.0;
    cpu_usage.total_time = cpu_usage.user_time + cpu_usage.system_time;
    return cpu_usage;
}

int main() {
    printf("CPU Usage Monitor\n");
    printf("-----------------\n");
    printf("Press Ctrl+C to exit\n");

    cpu_usage_t cpu_usage_measurements[NUM_MEASUREMENTS];
    int i = 0;

    while (1) {
        cpu_usage_measurements[i] = get_cpu_usage();
        i = (i + 1) % NUM_MEASUREMENTS;
        
        double average_user_time = 0.0;
        double average_system_time = 0.0;
        double average_total_time = 0.0;
        for (int j = 0; j < NUM_MEASUREMENTS; j++) {
            average_user_time += cpu_usage_measurements[j].user_time / NUM_MEASUREMENTS;
            average_system_time += cpu_usage_measurements[j].system_time / NUM_MEASUREMENTS;
            average_total_time += cpu_usage_measurements[j].total_time / NUM_MEASUREMENTS;
        }

        printf("User Time: %.2f%%\n", average_user_time * 100.0);
        printf("System Time: %.2f%%\n", average_system_time * 100.0);
        printf("Total Time: %.2f%%\n\n", average_total_time * 100.0);

        usleep(DISPLAY_REFRESH_RATE_MS * 1000);
    }

    return 0;
}