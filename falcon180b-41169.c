//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define PROC_FILE "/proc/stat"
#define CPU_USAGE_FILE "/proc/stat"
#define CPU_USAGE_LINE "cpu "

typedef struct {
    int user;
    int nice;
    int system;
    int idle;
} cpu_usage_t;

void get_cpu_usage(cpu_usage_t *cpu_usage) {
    FILE *fp = fopen(PROC_FILE, "r");
    if (fp == NULL) {
        printf("Error opening %s\n", PROC_FILE);
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, CPU_USAGE_LINE, strlen(CPU_USAGE_LINE)) == 0) {
            sscanf(line, "%*s %d %d %d %d", &cpu_usage->user, &cpu_usage->nice, &cpu_usage->system, &cpu_usage->idle);
            break;
        }
    }

    fclose(fp);
}

void print_cpu_usage(cpu_usage_t cpu_usage) {
    printf("CPU usage: ");
    printf("%d%% user, ", cpu_usage.user);
    printf("%d%% nice, ", cpu_usage.nice);
    printf("%d%% system, ", cpu_usage.system);
    printf("%d%% idle\n", cpu_usage.idle);
}

int main() {
    cpu_usage_t cpu_usage;
    while (1) {
        get_cpu_usage(&cpu_usage);
        print_cpu_usage(cpu_usage);
        sleep(1);
    }

    return 0;
}