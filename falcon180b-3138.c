//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Ken Thompson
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

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[1024];
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: could not open /proc/self/status\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "VmSize:", 8) == 0) {
            sscanf(line, "VmSize: %d kB", &processes[num_processes].memory_usage);
            num_processes++;
        }
    }

    fclose(fp);

    if (num_processes == 0) {
        printf("Error: could not find VmSize in /proc/self/status\n");
        return 1;
    }

    fp = fopen("/proc/self/task", "r");
    if (fp == NULL) {
        printf("Error: could not open /proc/self/task\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (sscanf(line, "%d", &processes[num_processes].pid)!= 1) {
            break;
        }

        if (num_processes >= MAX_PROCESSES) {
            printf("Error: too many processes\n");
            fclose(fp);
            return 1;
        }

        processes[num_processes].pid = processes[num_processes].pid; // store the pid in the pid field
        strncpy(processes[num_processes].name, line + 1, MAX_PROCESS_NAME_LENGTH); // copy the name of the process
        num_processes++;
    }

    fclose(fp);

    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d %s %d kB\n", processes[i].pid, processes[i].name, processes[i].memory_usage);
    }

    return 0;
}