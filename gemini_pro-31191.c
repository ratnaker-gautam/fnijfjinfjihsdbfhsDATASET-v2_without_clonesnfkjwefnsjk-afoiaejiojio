//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

// Custom data structures
typedef struct {
    char name[128];
    unsigned long long total;
    unsigned long long idle;
} CpuInfo;

// Global variables
CpuInfo info[16]; // Assumes 16 CPUs, adjust as needed
int num_cpus;

// Function declarations
int parse_cpuinfo(void);
void print_cpuusage(void);

int main(int argc, char *argv[]) {
    // Parse /proc/cpuinfo
    if (parse_cpuinfo() < 0) {
        fprintf(stderr, "Error parsing /proc/cpuinfo\n");
        return EXIT_FAILURE;
    }

    // Calculate CPU usage
    while (1) {
        // Sleep for 1 second
        sleep(1);

        // Get current CPU usage
        for (int i = 0; i < num_cpus; i++) {
            FILE *fp = fopen(info[i].name, "r");
            if (fp == NULL) {
                fprintf(stderr, "Error opening %s\n", info[i].name);
                return EXIT_FAILURE;
            }

            fscanf(fp, "cpu %*d bogomips %*llu\ntotal %llu\nidle %llu\n", &info[i].total, &info[i].idle);
            fclose(fp);
        }

        // Print CPU usage
        print_cpuusage();
    }

    return EXIT_SUCCESS;
}

int parse_cpuinfo(void) {
    FILE *fp = fopen("/proc/cpuinfo", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening /proc/cpuinfo\n");
        return -1;
    }

    char line[256];
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strncmp(line, "processor", 9) == 0) {
            int num = atoi(line + 10);
            if (num >= 16) {
                fprintf(stderr, "Too many CPUs\n");
                return -1;
            }

            num_cpus = num + 1;
        } else if (strncmp(line, "cpu MHz", 7) == 0) {
            char *p = line + 7;
            while (*p == ' ') p++;
            int i = atoi(p);
            if (i == 0) {
                fprintf(stderr, "Error parsing CPU MHz\n");
                return -1;
            }

            sprintf(info[i-1].name, "/sys/devices/system/cpu/cpu%d/cpufreq/scaling_cur_freq", i-1);
        }
    }

    fclose(fp);

    return 0;
}

void print_cpuusage(void) {
    printf("CPU Usage:\n");
    for (int i = 0; i < num_cpus; i++) {
        unsigned long long delta = info[i].total - info[i].idle;
        double usage = 100.0 * delta / info[i].total;
        printf("  CPU %d: %.2f%%\n", i, usage);
    }
}