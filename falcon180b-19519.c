//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1000
#define MAX_PROCESS_NAME_LENGTH 50
#define MAX_PROCESS_ID_LENGTH 20

typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    int pid;
    int ram_usage;
} Process;

int main() {
    FILE* fp;
    char line[1024];
    char name[MAX_PROCESS_NAME_LENGTH];
    char id[MAX_PROCESS_ID_LENGTH];
    int pid, ram_usage;
    int num_processes = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/self/status\n");
        return 1;
    }

    while (fgets(line, 1024, fp)!= NULL) {
        if (strncmp(line, "VmRSS:", 7) == 0) {
            sscanf(line, "VmRSS: %d kB", &ram_usage);
            break;
        }
    }

    fclose(fp);

    Process processes[MAX_PROCESSES];
    num_processes = 0;

    fp = fopen("/proc/self/task/", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/self/task/\n");
        return 1;
    }

    while (fgets(line, 1024, fp)!= NULL) {
        if (strncmp(line, "name:", 5) == 0) {
            sscanf(line, "name: %[^\n]", name);

            if (num_processes >= MAX_PROCESSES) {
                printf("Error: Too many processes\n");
                return 1;
            }

            pid = atoi(name);

            sprintf(id, "%d", pid);

            processes[num_processes].pid = pid;
            strcpy(processes[num_processes].name, name);
            processes[num_processes].ram_usage = ram_usage;

            num_processes++;
        }
    }

    fclose(fp);

    printf("PID\tName\tRAM Usage\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d kB\n", processes[i].pid, processes[i].name, processes[i].ram_usage);
    }

    return 0;
}