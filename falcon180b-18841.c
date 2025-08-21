//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define MAX_PROCESSES 1024

// Structure to hold process information
typedef struct {
    int pid;
    char name[32];
    int cpu_usage;
} Process;

int main() {
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    // Read all running processes
    FILE *fp = fopen("/proc/self/task/", "r");
    if (fp == NULL) {
        printf("Error: Failed to open /proc/self/task/\n");
        exit(1);
    }

    char line[64];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        int pid = atoi(line);

        // Read process name
        snprintf(line, sizeof(line), "/proc/%d/comm", pid);
        FILE *name_fp = fopen(line, "r");
        if (name_fp == NULL) {
            printf("Error: Failed to open %s\n", line);
            continue;
        }

        fgets(processes[num_processes].name, sizeof(processes[num_processes].name), name_fp);
        fclose(name_fp);

        // Read process CPU usage
        snprintf(line, sizeof(line), "/proc/%d/stat", pid);
        FILE *stat_fp = fopen(line, "r");
        if (stat_fp == NULL) {
            printf("Error: Failed to open %s\n", line);
            continue;
        }

        fscanf(stat_fp, "%*d %*s %*s %*s %*s %*s %*s %*s %*s %d", &processes[num_processes].cpu_usage);
        fclose(stat_fp);

        num_processes++;
    }

    fclose(fp);

    // Print process information
    printf("Process\tCPU Usage\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%-32s\t%d\n", processes[i].name, processes[i].cpu_usage);
    }

    return 0;
}