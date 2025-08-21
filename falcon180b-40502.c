//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PROCESSES 100

typedef struct {
    int pid;
    char name[64];
    int cpu_usage;
    int memory_usage;
} Process;

void update_processes(Process *processes, int num_processes) {
    FILE *fp;
    char line[1024];
    char *token;
    int i;

    for (i = 0; i < num_processes; i++) {
        sprintf(line, "/proc/%d/stat", processes[i].pid);
        if ((fp = fopen(line, "r"))!= NULL) {
            fgets(line, sizeof(line), fp);
            fclose(fp);

            token = strtok(line, " ");
            processes[i].cpu_usage = atoi(token);

            token = strtok(NULL, " ");
            processes[i].memory_usage = atoi(token);
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes;

    num_processes = 0;
    while (num_processes < MAX_PROCESSES) {
        if ((num_processes % 2) == 0) {
            strcpy(processes[num_processes].name, "Even Process");
        } else {
            strcpy(processes[num_processes].name, "Odd Process");
        }
        processes[num_processes].pid = num_processes + 1;
        num_processes++;
    }

    while (1) {
        update_processes(processes, num_processes);

        printf("\n");
        for (int i = 0; i < num_processes; i++) {
            printf("%-10d %-20s %-10d%% %-10d%%\n", processes[i].pid, processes[i].name, processes[i].cpu_usage, processes[i].memory_usage);
        }

        usleep(500000); // Sleep for half a second
    }

    return 0;
}