//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 16

typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    int pid;
    int memory_usage;
} Process;

int get_process_count() {
    FILE *fp;
    char line[1024];
    int count = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "VmSize:", 7) == 0) {
            count++;
        }
    }

    fclose(fp);
    return count;
}

void get_process_info(int pid, char *name, int *memory_usage) {
    FILE *fp;
    char line[1024];
    char filename[32];

    snprintf(filename, sizeof(filename), "/proc/%d/status", pid);

    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strncpy(name, line + 6, MAX_PROCESS_NAME_LENGTH - 1);
            name[MAX_PROCESS_NAME_LENGTH - 1] = '\0';
        } else if (strncmp(line, "VmSize:", 7) == 0) {
            *memory_usage = atoi(line + 7) / 1024;
        }
    }

    fclose(fp);
}

int main() {
    int process_count = get_process_count();
    Process processes[MAX_PROCESSES];
    int i;

    for (i = 0; i < process_count; i++) {
        processes[i].pid = i + 1;
        get_process_info(processes[i].pid, processes[i].name, &processes[i].memory_usage);
    }

    printf("Process\t\tMemory Usage (KB)\n");
    for (i = 0; i < process_count; i++) {
        printf("%-16s\t%d\n", processes[i].name, processes[i].memory_usage);
    }

    return 0;
}