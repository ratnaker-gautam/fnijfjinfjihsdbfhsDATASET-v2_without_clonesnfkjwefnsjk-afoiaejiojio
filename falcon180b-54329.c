//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    char name[20];
    int pid;
    int cpu_usage;
    int memory_usage;
} process_t;

void get_process_info(process_t *processes, int num_processes) {
    FILE *fp;
    char line[100];
    char *token;
    int i = 0;

    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/stat\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "cpu ", 4) == 0) {
            token = strtok(line, " ");
            while (token!= NULL) {
                processes[i].cpu_usage = atoi(token);
                token = strtok(NULL, " ");
            }
            i++;
        }
    }

    fclose(fp);
}

void get_memory_info(process_t *processes, int num_processes) {
    FILE *fp;
    char line[100];
    char *token;
    int i = 0;

    fp = fopen("/proc/meminfo", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/meminfo\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "MemTotal:", 9) == 0) {
            token = strtok(line, " ");
            while (token!= NULL) {
                processes[i].memory_usage = atoi(token) / 1024;
                token = strtok(NULL, " ");
            }
            i++;
        }
    }

    fclose(fp);
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    get_process_info(processes, MAX_PROCESSES);
    get_memory_info(processes, MAX_PROCESSES);

    printf("Process\tCPU Usage\tMemory Usage (KB)\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s\t\t%d%%\t\t%d\n", processes[i].name, processes[i].cpu_usage, processes[i].memory_usage);
    }

    return 0;
}