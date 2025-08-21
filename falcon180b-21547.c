//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/statvfs.h>

#define MAX_PROCESS_NUM 1024
#define MAX_PROCESS_NAME_LEN 16
#define MAX_PROCESS_CMDLINE_LEN 256

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LEN];
    char cmdline[MAX_PROCESS_CMDLINE_LEN];
    unsigned long long mem_size;
} Process;

void get_process_info(Process *processes, int count) {
    char path[64];
    sprintf(path, "/proc/%d/statm", processes[0].pid);
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        printf("Error: failed to open %s\n", path);
        return;
    }
    fscanf(fp, "%*d %*d %*d %*d %*d %*d %lu", &processes[0].mem_size);
    fclose(fp);

    // Read process name and command line
    sprintf(path, "/proc/%d/cmdline", processes[0].pid);
    FILE *cmd_fp = fopen(path, "r");
    if (cmd_fp == NULL) {
        printf("Error: failed to open %s\n", path);
        return;
    }
    fgets(processes[0].name, MAX_PROCESS_NAME_LEN, cmd_fp);
    fgets(processes[0].cmdline, MAX_PROCESS_CMDLINE_LEN, cmd_fp);
    fclose(cmd_fp);
}

void print_process_info(Process *processes, int count) {
    printf("PID\tName\tCommand Line\tMemory Usage (KB)\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t%s\t%s\t%lu\n", processes[i].pid, processes[i].name, processes[i].cmdline, processes[i].mem_size / 1024);
    }
}

int main() {
    Process processes[MAX_PROCESS_NUM];
    int process_count = 0;

    // Get list of running processes
    FILE *fp = fopen("/proc/self/task/", "r");
    if (fp == NULL) {
        printf("Error: failed to open /proc/self/task/\n");
        return 1;
    }
    char line[64];
    while (fgets(line, 64, fp)!= NULL) {
        int pid = atoi(line);
        if (process_count >= MAX_PROCESS_NUM) {
            printf("Warning: reached maximum process limit\n");
            break;
        }
        sprintf(processes[process_count].name, "Unknown");
        sprintf(processes[process_count].cmdline, "Unknown");
        processes[process_count].pid = pid;
        process_count++;
    }
    fclose(fp);

    // Get process information
    for (int i = 0; i < process_count; i++) {
        get_process_info(processes, 1);
    }

    // Print process information
    print_process_info(processes, process_count);

    return 0;
}