//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LEN 50

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LEN];
    int ram_usage;
} Process;

void get_processes(Process* processes, int num_processes) {
    FILE* fp;
    char line[1024];
    char* token;
    int i = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: cannot open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ":");
        if (token!= NULL) {
            if (strcmp(token, "VmSize") == 0) {
                processes[i].ram_usage = atoi(strtok(NULL, ":")) / 1024;
            }
        }
        i++;
    }

    fclose(fp);
}

int compare_ram_usage(const void* a, const void* b) {
    const Process* proc_a = (const Process*)a;
    const Process* proc_b = (const Process*)b;

    if (proc_a->ram_usage > proc_b->ram_usage) {
        return -1;
    } else if (proc_a->ram_usage < proc_b->ram_usage) {
        return 1;
    } else {
        return 0;
    }
}

void print_processes(Process* processes, int num_processes) {
    qsort(processes, num_processes, sizeof(Process), compare_ram_usage);

    printf("Process ID | Process Name | RAM Usage (MB)\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d | %s | %d\n", processes[i].pid, processes[i].name, processes[i].ram_usage);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    get_processes(processes, MAX_PROCESSES);
    num_processes = MAX_PROCESSES;

    print_processes(processes, num_processes);

    return 0;
}