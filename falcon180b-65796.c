//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_PROCESSES 1024
#define MAX_PROCESS_NAME_LEN 16

typedef struct process_info {
    int pid;
    char name[MAX_PROCESS_NAME_LEN];
    int ram_usage;
} ProcessInfo;

int get_process_info(int pid, char *name, int *ram_usage) {
    FILE *fp;
    char path[64];
    char line[256];
    int found = 0;

    snprintf(path, sizeof(path), "/proc/%d/stat", pid);

    fp = fopen(path, "r");
    if (fp == NULL) {
        printf("Error: Failed to open %s\n", path);
        return -1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            sscanf(line, "Name:%s", name);
            found = 1;
        } else if (strncmp(line, "VmSize:", 7) == 0) {
            *ram_usage = atoi(line + 7) / 1024;
        }
    }

    fclose(fp);

    if (!found) {
        printf("Error: Failed to find process name\n");
        return -1;
    }

    return 0;
}

void print_process_info(ProcessInfo *info) {
    printf("PID: %d\n", info->pid);
    printf("Name: %s\n", info->name);
    printf("RAM Usage: %d KB\n", info->ram_usage);
}

int main() {
    ProcessInfo processes[MAX_PROCESSES];
    int num_processes = 0;
    int i;

    for (i = 0; i < MAX_PROCESSES; i++) {
        int pid = i + 1;
        char name[MAX_PROCESS_NAME_LEN];
        int ram_usage;

        if (get_process_info(pid, name, &ram_usage)!= 0) {
            continue;
        }

        strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME_LEN - 1);
        processes[num_processes].pid = pid;
        processes[num_processes].ram_usage = ram_usage;
        num_processes++;
    }

    printf("Number of processes: %d\n", num_processes);

    for (i = 0; i < num_processes; i++) {
        print_process_info(&processes[i]);
    }

    return 0;
}