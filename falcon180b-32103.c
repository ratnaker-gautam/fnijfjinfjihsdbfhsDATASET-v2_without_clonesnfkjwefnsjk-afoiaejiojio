//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>

#define TIME_INTERVAL 1 // Time interval in seconds
#define MAX_PROCESSES 100 // Maximum number of processes to monitor

typedef struct {
    int pid;
    char name[16];
    float cpu_usage;
} Process;

int main() {
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    // Get the number of processes
    num_processes = get_num_processes();

    // Get the initial CPU usage of all processes
    get_cpu_usage(processes, num_processes);

    // Monitor CPU usage every TIME_INTERVAL seconds
    while (1) {
        sleep(TIME_INTERVAL);
        get_cpu_usage(processes, num_processes);
        print_cpu_usage(processes, num_processes);
    }

    return 0;
}

int get_num_processes() {
    int num_processes = 0;
    FILE *fp;
    char line[1024];

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Unable to open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "NumProcs:", 9) == 0) {
            num_processes = atoi(line + 9);
            break;
        }
    }

    fclose(fp);

    return num_processes;
}

void get_cpu_usage(Process processes[], int num_processes) {
    FILE *fp;
    char filename[16];
    int i;

    for (i = 0; i < num_processes; i++) {
        snprintf(filename, sizeof(filename), "/proc/%d/stat", processes[i].pid);
        fp = fopen(filename, "r");
        if (fp == NULL) {
            printf("Error: Unable to open /proc/%d/stat\n", processes[i].pid);
            exit(1);
        }

        fscanf(fp, "%*d %*s %*c %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d", &processes[i].cpu_usage);
        fclose(fp);
    }
}

void print_cpu_usage(Process processes[], int num_processes) {
    int i;

    printf("\n");
    printf("PID\tName\tCPU Usage\n");
    printf("-------------------------------------------------\n");

    for (i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%.2f%%\n", processes[i].pid, processes[i].name, processes[i].cpu_usage);
    }
}