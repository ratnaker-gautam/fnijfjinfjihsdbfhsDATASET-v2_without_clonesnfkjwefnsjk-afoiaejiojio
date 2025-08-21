//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 20

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    int memory_usage;
} Process;

int get_process_info(Process *processes, int num_processes) {
    FILE *fp;
    char buffer[1024];
    int i = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error opening /proc/self/status\n");
        return -1;
    }

    while (fgets(buffer, sizeof(buffer), fp)!= NULL) {
        if (i >= num_processes) {
            fclose(fp);
            return 0;
        }

        if (strncmp(buffer, "VmSize:", 7) == 0) {
            sscanf(buffer, "VmSize: %d kB", &processes[i].memory_usage);
        } else if (strncmp(buffer, "Name:", 5) == 0) {
            strncpy(processes[i].name, buffer + 6, MAX_PROCESS_NAME_LENGTH - 1);
            processes[i].name[MAX_PROCESS_NAME_LENGTH - 1] = '\0';
        }

        i++;
    }

    fclose(fp);
    return 0;
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;
    int i;

    printf("RAM usage monitor\n");

    while (1) {
        get_process_info(processes, MAX_PROCESSES);

        printf("Process ID\tProcess Name\tMemory Usage (kB)\n");
        for (i = 0; i < num_processes; i++) {
            printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].memory_usage);
        }

        sleep(5);
    }

    return 0;
}