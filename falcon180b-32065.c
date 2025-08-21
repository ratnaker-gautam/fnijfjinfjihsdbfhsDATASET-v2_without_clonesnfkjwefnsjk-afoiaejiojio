//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct process {
    char name[50];
    int pid;
    int memory;
} Process;

void print_processes(Process *processes, int num_processes) {
    printf("---------------\n");
    printf("| PID | Process | Memory |\n");
    printf("---------------\n");
    for (int i = 0; i < num_processes; i++) {
        printf("| %d | %s | %d KB |\n", processes[i].pid, processes[i].name, processes[i].memory);
    }
    printf("---------------\n");
}

int main() {
    FILE *fp;
    char line[100];
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 0;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strstr(line, "VmSize:")!= NULL) {
            int memory = atoi(line) / 1024; // Convert to KB
            char *pid_str = strtok(line, " ");
            int pid = atoi(pid_str);
            strcpy(processes[num_processes].name, "Main Process");
            processes[num_processes].pid = pid;
            processes[num_processes].memory = memory;
            num_processes++;
        } else if (strstr(line, "Name:")!= NULL) {
            char *name_str = strtok(line, " ");
            strcpy(processes[num_processes - 1].name, name_str); // Assign name to previous process
        }
    }

    fclose(fp);

    printf("Current RAM usage by processes:\n");
    print_processes(processes, num_processes);

    return 0;
}