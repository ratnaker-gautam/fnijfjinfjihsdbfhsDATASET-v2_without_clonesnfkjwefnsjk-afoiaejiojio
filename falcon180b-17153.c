//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/time.h>

#define DELTA_SEC 1

static int total_cpu_usage() {
    FILE *fp;
    char filename[50] = "/proc/stat";
    int total_cpu_time = 0;
    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }
    while (fscanf(fp, "%*s %*s %*s %*s %d", &total_cpu_time)!= EOF) {
        // do nothing
    }
    fclose(fp);
    return total_cpu_time;
}

static int get_cpu_usage(int previous_cpu_time) {
    FILE *fp;
    char filename[50] = "/proc/stat";
    int current_cpu_time, cpu_usage;
    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }
    while (fscanf(fp, "%*s %*s %*s %*s %d", &current_cpu_time)!= EOF) {
        // do nothing
    }
    fclose(fp);
    cpu_usage = (current_cpu_time - previous_cpu_time) / DELTA_SEC;
    return cpu_usage;
}

int main() {
    int total_cpu_time, previous_cpu_time = 0, cpu_usage;
    while (1) {
        total_cpu_time = total_cpu_usage();
        if (total_cpu_time == -1) {
            printf("Error getting total CPU time\n");
            exit(1);
        }
        cpu_usage = get_cpu_usage(previous_cpu_time);
        if (cpu_usage == -1) {
            printf("Error getting CPU usage\n");
            exit(1);
        }
        printf("CPU usage: %d%%\n", cpu_usage);
        sleep(DELTA_SEC);
        previous_cpu_time = total_cpu_time;
    }
    return 0;
}