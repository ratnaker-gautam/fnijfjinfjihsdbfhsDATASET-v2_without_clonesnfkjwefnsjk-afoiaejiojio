//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/sysinfo.h>
#include <sys/time.h>

#define MAX_CPUS 128
#define UPDATE_INTERVAL 1 // seconds

volatile sig_atomic_t stop_monitoring = 0;

void handle_signal(int signal) {
    stop_monitoring = 1;
}

void get_cpu_usage(double *usage, int cpu_count) {
    FILE *fp;
    char buffer[256];
    double idle_time = 0, total_time = 0;

    // Read CPU stats from /proc/stat
    fp = fopen("/proc/stat", "r");
    if (!fp) {
        perror("fopen /proc/stat failed");
        exit(EXIT_FAILURE);
    }

    while (fgets(buffer, sizeof(buffer), fp)) {
        if (strncmp(buffer, "cpu", 3) == 0) {
            double user, nice, system, idle, iowait, irq, softirq, steal, guest, guest_nice;

            sscanf(buffer, "cpu %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf",
                   &user, &nice, &system, &idle, &iowait, &irq, &softirq, &steal, &guest, &guest_nice);
            total_time = user + nice + system + idle + iowait + irq + softirq + steal + guest + guest_nice;
            idle_time = idle;
            break;
        }
    }

    fclose(fp);

    // Calculate CPU usage
    *usage = (total_time - idle_time) / total_time * 100;
}

void display_usage(int cpu_count) {
    double cpu_usage[MAX_CPUS];

    printf("\nCPU Usage Monitor\n");
    printf("---------------------------\n");

    while (!stop_monitoring) {
        for (int i = 0; i < cpu_count; i++) {
            get_cpu_usage(&cpu_usage[i], cpu_count);
            printf("CPU %d: %.2f%%\n", i, cpu_usage[i]);
        }
        printf("---------------------------\n");
        fflush(stdout);
        sleep(UPDATE_INTERVAL);
    }
}

int main(int argc, char *argv[]) {
    signal(SIGINT, handle_signal);
    
    struct sysinfo info;
    if (sysinfo(&info) != 0) {
        perror("sysinfo failed");
        return EXIT_FAILURE;
    }

    int cpu_count = sysconf(_SC_NPROCESSORS_ONLN);
    if (cpu_count > MAX_CPUS) {
        cpu_count = MAX_CPUS;
    }

    display_usage(cpu_count);

    printf("\nMonitoring stopped.\n");
    return EXIT_SUCCESS;
}