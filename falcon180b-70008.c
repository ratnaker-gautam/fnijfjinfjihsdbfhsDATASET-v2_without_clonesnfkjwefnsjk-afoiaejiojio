//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/statvfs.h>

#define MAX_PROCESSES 1024
#define MAX_PROCESS_NAME_LENGTH 16

typedef struct process {
    char name[MAX_PROCESS_NAME_LENGTH];
    int pid;
    int mem_usage;
} Process;

void get_processes(Process *processes) {
    FILE *fp;
    char line[1024];
    char *token;
    int count = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error opening /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, 1024, fp)!= NULL) {
        token = strtok(line, ": ");
        if (token == NULL)
            continue;
        if (strcmp(token, "VmSize") == 0) {
            sscanf(line, "VmSize: %d kB", &processes[count].mem_usage);
        } else if (strcmp(token, "Name") == 0) {
            strcpy(processes[count].name, token);
        }
    }

    fclose(fp);
}

void get_mem_info(int *total_mem, int *free_mem) {
    struct statvfs buf;

    if (statvfs("/", &buf) == 0) {
        *total_mem = buf.f_blocks * buf.f_bsize;
        *free_mem = buf.f_bavail * buf.f_bsize;
    } else {
        printf("Error getting memory info\n");
        exit(1);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;
    int total_mem, free_mem;
    int i;

    get_processes(processes);
    num_processes = 0;
    for (i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].mem_usage > 0) {
            num_processes++;
        }
    }

    get_mem_info(&total_mem, &free_mem);

    printf("Total memory: %d MB\n", total_mem / (1024 * 1024));
    printf("Free memory: %d MB\n", free_mem / (1024 * 1024));
    printf("RAM usage by processes:\n");
    for (i = 0; i < num_processes; i++) {
        printf("%s: %d KB\n", processes[i].name, processes[i].mem_usage);
    }

    return 0;
}